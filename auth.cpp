#include "auth.h"
#include "employe.h"
#include "mailer.h"
#include <QCryptographicHash>
#include <QDateTime>
#include <QRandomGenerator>
#include <QStringList>

namespace {

struct Compte {
    QString email;          // identifiant de connexion (en minuscules)
    QString destCode;       // adresse qui reçoit le code de vérification (vide = pas de code)
    QString nom;            // nom affiché
    bool admin = false;     // true = accès à toutes les sections
    int section = 0;        // section autorisée (ignoré si admin)
};

// Compte administrateur intégré (n'existe pas dans la base) : sert à créer les premiers employés.
// Mot de passe par défaut : admin123.   Pour le changer :  echo -n "nouveau" | sha256sum
const char *ADMIN_EMAIL = "admin";
const char *ADMIN_HASH  = "240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9";

const int CODE_VALIDITE_MIN = 10;     // durée de validité du code
const int CODE_ESSAIS_MAX   = 3;      // essais avant de devoir demander un nouveau code

Compte s_attente;                     // identifiants validés, code pas encore saisi
bool   s_attenteOk = false;
Compte s_courant;                     // session ouverte
bool   s_ouverte = false;

QString s_code;                       // dernier code envoyé
QDateTime s_codeExpire;
int s_essais = 0;

QString sha256(const QString &s)
{
    return QString(QCryptographicHash::hash(s.toUtf8(), QCryptographicHash::Sha256).toHex());
}

// minuscules sans accents : « Équipements » -> « equipements »
QString simplifier(const QString &s)
{
    QString n = s.normalized(QString::NormalizationForm_D).toLower();
    QString r;
    for (const QChar &c : n)
        if (c.category() != QChar::Mark_NonSpacing) r += c;
    return r.trimmed();
}

} // namespace

int Session::sectionPourDepartement(const QString &departement)
{
    const QString d = simplifier(departement);
    if (d.contains("personnel") || d.contains("ressources") || d == "rh") return 1;
    if (d.contains("equip") || d.contains("maintenance"))                 return 2;
    if (d.contains("production") || d.contains("stock"))                  return 3;
    if (d.contains("commande"))                                           return 4;
    if (d.contains("livraison") || d.contains("logistique"))              return 5;
    return 0;
}

Session::Resultat Session::verifierIdentifiants(const QString &email, const QString &password)
{
    s_attenteOk = false;
    s_code.clear();
    const QString id = email.trimmed().toLower();

    if (id == ADMIN_EMAIL) {
        if (sha256(password) != ADMIN_HASH) return Resultat::Refuse;
        s_attente = Compte{ id, QString(), "Administrateur", true, 0 };
        s_attenteOk = true;
        return Resultat::Ok;
    }

    QString nom, departement, mailEnBase;
    if (!Employe::authentifier(id, password, &nom, &departement, &mailEnBase))
        return Resultat::Refuse;

    const int section = sectionPourDepartement(departement);
    if (section == 0) return Resultat::SansAcces;

    s_attente = Compte{ id, mailEnBase, nom, false, section };
    s_attenteOk = true;
    return Resultat::Ok;
}

bool Session::codeRequis()    { return s_attenteOk && !s_attente.destCode.isEmpty(); }
QString Session::emailCode()  { return s_attente.destCode; }
int Session::essaisRestants() { return qMax(0, CODE_ESSAIS_MAX - s_essais); }

bool Session::envoyerCode(QString *erreur)
{
    if (!codeRequis()) { if (erreur) *erreur = "Aucune connexion en cours."; return false; }

    const QString code = QString::number(QRandomGenerator::securelySeeded().bounded(100000, 1000000));
    const QString corps =
        "Bonjour " + s_attente.nom + ",\n\n"
        "Votre code de vérification WaterFlow est :\n\n    " + code + "\n\n"
        "Il est valable " + QString::number(CODE_VALIDITE_MIN) + " minutes. "
        "Si vous n'êtes pas à l'origine de cette connexion, ignorez ce message et prévenez votre administrateur.\n\n"
        "WaterFlow";

    if (!Mailer::envoyer(s_attente.destCode, "WaterFlow : votre code de vérification", corps, erreur))
        return false;

    s_code = code;
    s_codeExpire = QDateTime::currentDateTime().addSecs(CODE_VALIDITE_MIN * 60);
    s_essais = 0;
    return true;
}

Session::ResultatCode Session::verifierCode(const QString &code)
{
    if (!s_attenteOk || s_code.isEmpty()) return ResultatCode::Expire;
    if (QDateTime::currentDateTime() > s_codeExpire) { s_code.clear(); return ResultatCode::Expire; }

    if (code.trimmed() == s_code) {
        s_code.clear();
        ouvrirSession();
        return ResultatCode::Valide;
    }
    if (++s_essais >= CODE_ESSAIS_MAX) { s_code.clear(); return ResultatCode::TropDEssais; }
    return ResultatCode::Incorrect;
}

void Session::ouvrirSession()
{
    if (!s_attenteOk) return;
    s_courant = s_attente;
    s_ouverte = true;
    s_attenteOk = false;
}

void Session::logout()
{
    s_ouverte = false;
    s_attenteOk = false;
    s_code.clear();
    s_courant = Compte();
    s_attente = Compte();
}

bool Session::isLoggedIn() { return s_ouverte; }
bool Session::isAdmin()    { return s_ouverte && s_courant.admin; }
QString Session::nom()     { return s_ouverte ? s_courant.nom   : QString(); }
QString Session::email()   { return s_ouverte ? s_courant.email : QString(); }

bool Session::canAccess(int menuRow)
{
    if (!s_ouverte) return false;
    if (s_courant.admin) return true;
    return s_courant.section == menuRow;
}

QString Session::nomSection(int menuRow)
{
    static const QStringList noms = {
        "Tableau de bord", "Personnel", "Équipements", "Production & stocks",
        "Commandes", "Livraisons", "Statistiques", "Alertes"
    };
    return noms.value(menuRow);
}
