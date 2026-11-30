#pragma once
#include <QElapsedTimer>
#include <QObject>
#include <QSerialPort>
#include <QString>

// Surveillance du niveau de la cuve : Arduino <-> Qt <-> base Oracle
// Arduino envoie "NIVEAU:75" ; Qt enregistre la mesure, lit le seuil dans la
// base, puis répond 'A' (alarme) ou 'N' (normal).
class Cuve : public QObject {
    Q_OBJECT
public:
    explicit Cuve(QObject *parent = nullptr);

    bool connecter();    // cherche le port USB de l'Arduino et l'ouvre
    void deconnecter();
    bool estConnectee() const { return m_port.isOpen(); }

    // traite une ligne reçue ; retourne 'A', 'N' ou 0 (rien à envoyer)
    char traiterLigne(const QString &ligne);

    // --- base de données (tables CUVE_PARAM et MESURE_CUVE, voir cuve.sql) ---
    static bool lireSeuil(int &seuil);
    static bool enregistrerMesure(int niveau, bool alerte);

signals:
    void etat(const QString &texte, bool alerte);
    void connexionPerdue();

private:
    void lirePort();

    QSerialPort m_port;
    int m_dernierNiveau = -1;      // dernière mesure enregistrée
    bool m_derniereAlerte = false;
    QElapsedTimer m_depuis;        // temps depuis le dernier enregistrement
};
