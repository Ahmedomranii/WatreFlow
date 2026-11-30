#include "lot.h"
#include <QMap>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>

namespace WF {
int maxStock(const QString &product) {
    static const QMap<QString, int> m{{"Eau plate 0,5 L", 22500},
                                      {"Eau plate 1,5 L", 15000},
                                      {"Eau gazeuse 0,5 L", 13000},
                                      {"Bonbonne 19 L", 3300}};
    return m.value(product, 10000);
}

// quantité prévue pour un lot de chaque produit
// VALEURS SUPPOSÉES : à remplacer par les vrais objectifs de l'usine
int objectif(const QString &product) {
    static const QMap<QString, int> m{{"Eau plate 0,5 L", 40000},
                                      {"Eau plate 1,5 L", 30000},
                                      {"Eau gazeuse 0,5 L", 30000},
                                      {"Bonbonne 19 L", 2000}};
    return m.value(product, 10000);
}
} // namespace WF

// ---------------------------------------------------------------------------
//  JSON (mode hors ligne)
// ---------------------------------------------------------------------------
QJsonObject Lot::toJson() const {
    QJsonObject o;
    o["id"] = id;
    o["dateTime"] = dateTime.toString(Qt::ISODate);
    o["line"] = line;
    o["product"] = product;
    o["produced"] = produced;
    o["stock"] = stock;
    o["threshold"] = threshold;
    o["operator"] = operatorName;
    o["status"] = status;
    return o;
}

Lot Lot::fromJson(const QJsonObject &o) {
    Lot l;
    l.id = o["id"].toInt();
    l.dateTime = QDateTime::fromString(o["dateTime"].toString(), Qt::ISODate);
    l.line = o["line"].toString();
    l.product = o["product"].toString();
    l.produced = o["produced"].toInt();
    l.stock = o["stock"].toInt();
    l.threshold = o["threshold"].toInt();
    l.operatorName = o["operator"].toString();
    l.status = o["status"].toString();
    // anciens fichiers : « Planifié » n'existe plus dans le cahier des charges
    if (!WF::statuses().contains(l.status))
        l.status = "En cours";
    return l;
}

// ---------------------------------------------------------------------------
//  Oracle : CRUD
// ---------------------------------------------------------------------------
namespace {
QString g_lastError;

// exécute une requête préparée et mémorise l'erreur éventuelle
bool run(QSqlQuery &q) {
    if (q.exec()) {
        g_lastError.clear();
        return true;
    }
    g_lastError = q.lastError().text();
    return false;
}
} // namespace

QString Lot::lastError() {
    return g_lastError;
}

bool Lot::ajouter() {
    // 1) numéro du nouveau lot : plus grand id + 1 (comme les autres modules)
    QSqlQuery seq;
    seq.prepare("SELECT NVL(MAX(ID_PRODUIT), 0) + 1 FROM PRODUIT");
    if (!run(seq))
        return false;
    if (!seq.next()) {
        g_lastError = "Impossible de calculer le numéro du nouveau lot.";
        return false;
    }
    id = seq.value(0).toInt();

    // 2) insertion (requête préparée : protège contre l'injection SQL)
    QSqlQuery q;
    q.prepare("INSERT INTO PRODUIT (ID_PRODUIT, DATE_HEURE_PRODUCTION, LIGNE_PRODUCTION, PRODUIT, "
              "QUANTITE_PRODUITE, QUANTITE_STOCK, SEUIL_ALERTE_STOCK, OPERATEUR_RESPONSABLE, STATUT) "
              "VALUES (:id, :date, :ligne, :produit, :qte, :stock, :seuil, :operateur, :statut)");
    q.bindValue(":id", id);
    q.bindValue(":date", dateTime);
    q.bindValue(":ligne", line);
    q.bindValue(":produit", product);
    q.bindValue(":qte", produced);
    q.bindValue(":stock", stock);
    q.bindValue(":seuil", threshold);
    q.bindValue(":operateur", operatorName);
    q.bindValue(":statut", status);
    return run(q);
}

bool Lot::modifier() const {
    QSqlQuery q;
    q.prepare("UPDATE PRODUIT SET DATE_HEURE_PRODUCTION = :date, LIGNE_PRODUCTION = :ligne, "
              "PRODUIT = :produit, QUANTITE_PRODUITE = :qte, QUANTITE_STOCK = :stock, "
              "SEUIL_ALERTE_STOCK = :seuil, OPERATEUR_RESPONSABLE = :operateur, STATUT = :statut "
              "WHERE ID_PRODUIT = :id");
    q.bindValue(":date", dateTime);
    q.bindValue(":ligne", line);
    q.bindValue(":produit", product);
    q.bindValue(":qte", produced);
    q.bindValue(":stock", stock);
    q.bindValue(":seuil", threshold);
    q.bindValue(":operateur", operatorName);
    q.bindValue(":statut", status);
    q.bindValue(":id", id);
    if (!run(q))
        return false;
    if (q.numRowsAffected() == 0) {
        g_lastError = QString("Lot %1 introuvable dans la base.").arg(id);
        return false;
    }
    return true;
}

bool Lot::supprimer(int id) {
    QSqlQuery q;
    q.prepare("DELETE FROM PRODUIT WHERE ID_PRODUIT = :id");
    q.bindValue(":id", id);
    if (!run(q))
        return false;
    if (q.numRowsAffected() == 0) {
        g_lastError = QString("Lot %1 introuvable dans la base.").arg(id);
        return false;
    }
    return true;
}

QSqlQueryModel *Lot::afficher() {
    auto *model = new QSqlQueryModel;
    model->setQuery("SELECT ID_PRODUIT, DATE_HEURE_PRODUCTION, LIGNE_PRODUCTION, PRODUIT, QUANTITE_PRODUITE, "
                    "QUANTITE_STOCK, SEUIL_ALERTE_STOCK, OPERATEUR_RESPONSABLE, STATUT FROM PRODUIT "
                    "ORDER BY DATE_HEURE_PRODUCTION DESC, ID_PRODUIT DESC");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID lot"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date / heure"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Ligne"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Produit"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Qté produite"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Stock"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr("Seuil"));
    model->setHeaderData(7, Qt::Horizontal, QObject::tr("Opérateur"));
    model->setHeaderData(8, Qt::Horizontal, QObject::tr("Statut"));
    if (model->lastError().isValid())
        g_lastError = model->lastError().text();
    else
        g_lastError.clear();
    return model;
}

QVector<QPair<QString, int>> Lot::totauxPar(const QString &colonne) {
    QVector<QPair<QString, int>> res;
    // le nom de colonne ne peut pas être « bindé » : on n'accepte que 2 valeurs connues
    if (colonne != "PRODUIT" && colonne != "LIGNE")
        return res;
    const QString champ = (colonne == "LIGNE") ? "LIGNE_PRODUCTION" : "PRODUIT"; // nom dans la table
    QSqlQuery q;
    q.prepare("SELECT " + champ + ", SUM(QUANTITE_PRODUITE) FROM PRODUIT GROUP BY " +
              champ + " ORDER BY " + champ);
    if (!run(q))
        return res;
    while (q.next())
        res.append(qMakePair(q.value(0).toString(), q.value(1).toInt()));
    return res;
}

// ---------------------------------------------------------------------------
//  Prévision : demande réelle lue dans la table COMMANDE (module Commandes)
// ---------------------------------------------------------------------------
bool Lot::demandeMoyenne7Jours(int &moyenne) {
    const QDate aujourdhui = QDate::currentDate();
    QSqlQuery q;
    q.prepare("SELECT NVL(SUM(QUANTITE), 0) FROM COMMANDE "
              "WHERE DATE_COMMANDE >= :debut AND DATE_COMMANDE < :fin "
              "AND NVL(STATUT, 'En attente') <> 'Annulée'");
    q.bindValue(":debut", QDateTime(aujourdhui.addDays(-6), QTime(0, 0)));
    q.bindValue(":fin", QDateTime(aujourdhui.addDays(1), QTime(0, 0)));
    if (!run(q) || !q.next())
        return false;
    moyenne = qRound(q.value(0).toDouble() / 7.0);
    return true;
}
