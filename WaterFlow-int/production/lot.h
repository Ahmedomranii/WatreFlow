#pragma once
#include <QDateTime>
#include <QJsonObject>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>

class QSqlQueryModel;

// ---------------------------------------------------------------------------
//  Un lot de production (entité « Production » du cahier des charges)
//  Les méthodes ajouter / modifier / supprimer / afficher parlent à Oracle
//  (table PRODUIT, voir production.sql). Aucune autre classe n'écrit de SQL.
// ---------------------------------------------------------------------------
struct Lot {
    int       id = 0;
    QDateTime dateTime;
    QString   line;          // "Ligne 1" ...
    QString   product;       // "Eau plate 0,5 L" ...
    int       produced = 0;  // quantité produite
    int       stock = 0;     // stock après production
    int       threshold = 0; // seuil d'alerte du lot
    QString   operatorName;
    QString   status;        // En cours / Terminé / Contrôlé

    // --- fichier JSON local (mode hors ligne, sans Oracle) ---
    QJsonObject toJson() const;
    static Lot  fromJson(const QJsonObject &o);

    // --- CRUD Oracle ---
    bool ajouter();                    // INSERT : le nouvel id vient de SEQ_PRODUCTION
    bool modifier() const;             // UPDATE du lot ayant cet id
    static bool supprimer(int id);     // DELETE
    static QSqlQueryModel *afficher(); // SELECT * (l'appelant doit faire delete du modèle)

    // --- statistiques : quantité produite par produit ou par ligne (GROUP BY) ---
    // colonne = "PRODUIT" ou "LIGNE" (autre valeur -> liste vide)
    static QVector<QPair<QString, int>> totauxPar(const QString &colonne);

    // demande moyenne par jour sur les 7 derniers jours (aujourd'hui inclus), commandes annulées exclues
    // retourne false si la table COMMANDE ne peut pas être lue
    static bool demandeMoyenne7Jours(int &moyenne);

    // dernier message d'erreur Oracle (vide si tout va bien)
    static QString lastError();
};

// ---------------------------------------------------------------------------
//  Paramètres métier (à adapter facilement)
// ---------------------------------------------------------------------------
namespace WF {

inline const QStringList &products() {
    static const QStringList p{"Eau plate 0,5 L", "Eau plate 1,5 L",
                               "Eau gazeuse 0,5 L", "Bonbonne 19 L"};
    return p;
}
inline const QStringList &lines() {
    static const QStringList l{"Ligne 1", "Ligne 2", "Ligne 3", "Ligne 4"};
    return l;
}
inline const QStringList &statuses() {
    static const QStringList s{"En cours", "Terminé", "Contrôlé"}; // cahier des charges
    return s;
}

constexpr int kAlertPercent = 10;   // alerte rouge si stock < 10 % du max
constexpr int kReorderPercent = 30; // recommandation de production si < 30 %

int maxStock(const QString &product); // capacité maximale de stock par produit
int objectif(const QString &product); // quantité prévue par lot (taux de rendement)

inline QString fmt(int n) { // 24000 -> "24 000"
    QString s = QString::number(qAbs(n));
    for (int i = s.size() - 3; i > 0; i -= 3)
        s.insert(i, QChar(0x00A0));
    return (n < 0 ? "-" : "") + s;
}

} // namespace WF
