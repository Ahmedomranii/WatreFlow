#include "connection.h"
#include "mainwindow.h"
#include <QApplication>
#include <QFont>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("WaterFlow");
    app.setOrganizationName("WaterFlow");

    QFont f;
    f.setFamilies({"Poppins", "Segoe UI", "Noto Sans", "Arial"});
    f.setPointSize(9);
    app.setFont(f);

    // Connexion Oracle (Singleton). Si elle échoue, l'application démarre en
    // mode hors ligne (fichier local) pour ne pas bloquer le travail.
    Connection &c = Connection::createInstance();
    if (!c.createConnection()) {
        const QSqlDatabase db = QSqlDatabase::database();
        const QString err = db.isValid()
            ? db.lastError().text()
            : "Le pilote Qt QODBC n'a pas pu être chargé (plugin ODBC ou bibliothèque ODBC manquante).";
        QMessageBox::warning(nullptr, "Base de données Oracle",
                             "Connexion impossible :\n" + err +
                                 "\n\nL'application démarre en mode HORS LIGNE (données locales).");
    }

    MainWindow w;
    w.show();
    return app.exec();
}
