#include "mailer.h"
#include "smtp_config.h"
#include <QSslSocket>
#include <QDateTime>
#include <QLocale>

namespace {

const int DELAI_MS = 15000;

// Lit une réponse SMTP (éventuellement sur plusieurs lignes) et compare son code à celui attendu.
bool lireReponse(QSslSocket &s, int attendu, QString &erreur)
{
    while (true) {
        while (!s.canReadLine()) {
            if (!s.waitForReadyRead(DELAI_MS)) {
                erreur = "Délai dépassé en attendant le serveur e-mail.";
                return false;
            }
        }
        const QString ligne = QString::fromUtf8(s.readLine()).trimmed();
        const bool derniere = ligne.size() < 4 || ligne.at(3) != QChar('-');
        if (!derniere) continue;
        if (ligne.left(3).toInt() != attendu) {
            erreur = "Réponse inattendue du serveur e-mail : " + ligne;
            return false;
        }
        return true;
    }
}

bool commande(QSslSocket &s, const QByteArray &cmd, int attendu, QString &erreur)
{
    s.write(cmd + "\r\n");
    if (!s.waitForBytesWritten(DELAI_MS)) {
        erreur = "Envoi impossible vers le serveur e-mail.";
        return false;
    }
    return lireReponse(s, attendu, erreur);
}

QByteArray base64Lignes(const QByteArray &data)
{
    const QByteArray b = data.toBase64();
    QByteArray out;
    for (int i = 0; i < b.size(); i += 76)
        out += b.mid(i, 76) + "\r\n";
    return out;
}

} // namespace

bool Mailer::envoyer(const QString &destinataire, const QString &sujet, const QString &corps, QString *erreur)
{
    QString err;
    auto fin = [&](bool ok) { if (erreur) *erreur = err; return ok; };

    if (!SmtpConfig::estConfigure()) {
        err = "l'envoi d'e-mails n'est pas configuré (voir smtp_config.h).";
        return fin(false);
    }

    QSslSocket s;
    s.connectToHostEncrypted(SmtpConfig::hote, SmtpConfig::port);
    if (!s.waitForEncrypted(DELAI_MS)) {
        err = "connexion au serveur e-mail impossible : " + s.errorString();
        return fin(false);
    }
    const QByteArray from = SmtpConfig::utilisateur.toUtf8();
    const QByteArray to   = destinataire.trimmed().toUtf8();

    if (!lireReponse(s, 220, err)) return fin(false);
    if (!commande(s, "EHLO waterflow", 250, err)) return fin(false);
    if (!commande(s, "AUTH LOGIN", 334, err)) return fin(false);
    if (!commande(s, from.toBase64(), 334, err)) return fin(false);
    if (!commande(s, SmtpConfig::motDePasse.toUtf8().toBase64(), 235, err)) return fin(false);
    if (!commande(s, "MAIL FROM:<" + from + ">", 250, err)) return fin(false);
    if (!commande(s, "RCPT TO:<" + to + ">", 250, err)) return fin(false);
    if (!commande(s, "DATA", 354, err)) return fin(false);

    QByteArray msg;
    msg += "From: =?UTF-8?B?" + SmtpConfig::nomExpediteur.toUtf8().toBase64() + "?= <" + from + ">\r\n";
    msg += "To: <" + to + ">\r\n";
    msg += "Subject: =?UTF-8?B?" + sujet.toUtf8().toBase64() + "?=\r\n";
    msg += "Date: " + QLocale::c().toString(QDateTime::currentDateTimeUtc(), "ddd, dd MMM yyyy HH:mm:ss").toUtf8() + " +0000\r\n";
    msg += "MIME-Version: 1.0\r\n";
    msg += "Content-Type: text/plain; charset=UTF-8\r\n";
    msg += "Content-Transfer-Encoding: base64\r\n\r\n";
    msg += base64Lignes(corps.toUtf8());
    msg += ".";                       // fin de DATA (corps en base64 : aucune ligne ne commence par un point)
    if (!commande(s, msg, 250, err)) return fin(false);

    QString ignore;
    commande(s, "QUIT", 221, ignore);
    err.clear();
    return fin(true);
}
