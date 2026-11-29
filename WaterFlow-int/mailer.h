#ifndef MAILER_H
#define MAILER_H

#include <QString>

// Envoi d'e-mails par SMTP (SSL direct, AUTH LOGIN). Qt n'a pas de client SMTP intégré :
// cette classe en fournit un minimal. La configuration est dans smtp_config.h.
class Mailer
{
public:
    // true si le serveur a accepté le message ; sinon *erreur contient la raison.
    static bool envoyer(const QString &destinataire, const QString &sujet,
                        const QString &corps, QString *erreur = nullptr);
};

#endif // MAILER_H
