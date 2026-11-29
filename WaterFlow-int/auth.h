#ifndef AUTH_H
#define AUTH_H

#include <QString>

// Session de l'utilisateur connecté + droits d'accès par menu.
//
// Les comptes sont ceux de la table EMPLOYE (e-mail + mot de passe haché). Le DEPARTEMENT de l'employé
// détermine l'unique menu qu'il peut ouvrir. Seul le compte « admin » (intégré, pas dans la base) voit tout :
// il sert à créer le premier employé.
//
// Connexion en 2 étapes :
//   1. verifierIdentifiants()  : e-mail + mot de passe
//   2. envoyerCode() puis verifierCode() : code à 6 chiffres envoyé par e-mail à l'adresse saisie à la
//      création de l'employé. La session ne s'ouvre qu'avec le bon code.
//
// Numéros de section (identiques à Qt::UserRole des éléments du menu de MainWindow) :
//   1 Personnel   2 Équipements   3 Production & stocks   4 Commandes   5 Livraisons
class Session
{
public:
    enum class Resultat { Refuse, SansAcces, Ok };
    enum class ResultatCode { Valide, Incorrect, Expire, TropDEssais };

    static Resultat verifierIdentifiants(const QString &email, const QString &password);
    static bool codeRequis();                       // false pour le compte admin intégré
    static QString emailCode();                     // adresse qui reçoit le code
    static bool envoyerCode(QString *erreur = nullptr);   // génère un code et l'envoie par e-mail
    static ResultatCode verifierCode(const QString &code);  // ouvre la session si le code est bon
    static int essaisRestants();
    static void ouvrirSession();                    // ouvre directement la session (admin intégré)
    static void logout();

    static bool isLoggedIn();
    static bool isAdmin();
    static QString nom();                           // nom affiché
    static QString email();

    // true si l'utilisateur connecté a le droit d'ouvrir cette section du menu.
    static bool canAccess(int menuRow);

    // Libellé d'une section du menu (ex. 1 -> "Personnel").
    static QString nomSection(int menuRow);

    // Section ouverte par un département (0 = aucune). Ex. "Production & stocks" -> 3.
    static int sectionPourDepartement(const QString &departement);
};

#endif // AUTH_H
