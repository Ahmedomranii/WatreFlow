#include "cuve.h"
#include <QDateTime>
#include <QSqlQuery>

Cuve::Cuve(QObject *parent) : QObject(parent) {
    // des données arrivent de la carte
    connect(m_arduino.getserial(), &QSerialPort::readyRead, this, &Cuve::lirePort);
    // câble débranché
    connect(m_arduino.getserial(), &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError e) {
        if (e == QSerialPort::ResourceError) {
            deconnecter();
            emit connexionPerdue();
        }
    });
}

bool Cuve::connecter() {
    return m_arduino.connect_arduino() == 0;
}

void Cuve::deconnecter() {
    m_arduino.close_arduino();
}

void Cuve::lirePort() {
    QByteArray ligne = m_arduino.read_from_arduino();
    while (!ligne.isEmpty()) {
        const char ordre = traiterLigne(QString::fromUtf8(ligne).trimmed());
        if (ordre != 0)
            m_arduino.write_to_arduino(QByteArray(1, ordre));
        ligne = m_arduino.read_from_arduino();
    }
}

char Cuve::traiterLigne(const QString &ligne) {
    if (ligne == "ERREUR") {
        emit etat("Cuve : le capteur ne répond pas.", false);
        return 0;
    }
    if (!ligne.startsWith("NIVEAU:"))
        return 0;
    bool ok = false;
    const int niveau = ligne.mid(7).toInt(&ok);
    if (!ok || niveau < 0 || niveau > 100)
        return 0;

    int seuil = 0;
    if (!lireSeuil(seuil)) { // le seuil vient toujours de la base
        emit etat("Cuve : lecture du seuil impossible dans la base.", false);
        return 0;
    }
    const bool alerte = niveau < seuil;
    QString texte = QString("Cuve : %1 % (seuil %2 %)").arg(niveau).arg(seuil);
    if (alerte)
        texte += " - réapprovisionnement !";

    // on n'enregistre pas chaque seconde : seulement si le niveau change de 5 %,
    // si l'alerte change, ou après 60 secondes
    if (m_dernierNiveau < 0 || qAbs(niveau - m_dernierNiveau) >= 5 ||
        alerte != m_derniereAlerte || m_depuis.elapsed() >= 60000) {
        if (enregistrerMesure(niveau, alerte)) {
            m_dernierNiveau = niveau;
            m_derniereAlerte = alerte;
            m_depuis.start();
        } else {
            texte += " (mesure non enregistrée)";
        }
    }
    emit etat(texte, alerte);
    return alerte ? 'A' : 'N';
}

bool Cuve::lireSeuil(int &seuil) {
    QSqlQuery q;
    if (!q.exec("SELECT SEUIL FROM CUVE_PARAM WHERE ID = 1") || !q.next())
        return false;
    seuil = q.value(0).toInt();
    return true;
}

bool Cuve::enregistrerMesure(int niveau, bool alerte) {
    QSqlQuery q;
    q.prepare("INSERT INTO MESURE_CUVE (ID_MESURE, DATE_MESURE, NIVEAU, ALERTE) "
              "SELECT NVL(MAX(ID_MESURE), 0) + 1, :date, :niveau, :alerte FROM MESURE_CUVE");
    q.bindValue(":date", QDateTime::currentDateTime());
    q.bindValue(":niveau", niveau);
    q.bindValue(":alerte", alerte ? 1 : 0);
    return q.exec();
}
