#include "mainwindow.h"
#include "logindialog.h"
#include "connection.h"
#include "auth.h"
#include "style.h"
#include <QApplication>
#include <QDebug>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1. Appliquer le style (couleurs)
    a.setStyle("Fusion");
    a.setStyleSheet(kStyleSheet);

    // 2. Connexion à la base de données
    Connection& dbConn = Connection::createInstance();
    if (!dbConn.createConnection()) {
        QMessageBox::critical(nullptr, "Base de données",
            "Connexion à la base Oracle impossible :\n" + dbConn.lastError()
            + "\n\nVérifiez qu'Oracle XE est démarré (service OracleServiceXE)\n"
              "et que le schéma WATERFLOW a été créé (scripts du dossier sql/).");
        return 1;
    }

    // 3. Connexion (e-mail + mot de passe + code reçu par e-mail), puis fenêtre principale.
    //    « Se déconnecter » ferme la fenêtre et revient à la connexion.
    while (true) {
        Session::logout();
        LoginDialog login;
        if (login.exec() != QDialog::Accepted)
            return 0;

        MainWindow w;                       // le menu dépend de la session ouverte
        bool deconnexion = false;
        QObject::connect(&w, &MainWindow::deconnexionDemandee, [&] { deconnexion = true; w.close(); });
        w.show();
        a.exec();
        if (!deconnexion)
            break;
    }
    return 0;
}