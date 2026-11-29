#ifndef SMTP_CONFIG_H
#define SMTP_CONFIG_H

#include <QString>

namespace SmtpConfig {
inline const QString hote          = QStringLiteral("smtp.gmail.com");
constexpr quint16    port          = 465;
inline const QString utilisateur   = QStringLiteral("saadaouidhia1@gmail.com");
inline const QString motDePasse    = QStringLiteral("dvvvkgfsribqiqad");
inline const QString nomExpediteur = QStringLiteral("WaterFlow");

inline bool estConfigure() { return !utilisateur.startsWith(QLatin1String("votre.adresse")); }
}

#endif // SMTP_CONFIG_H