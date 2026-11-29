#include "connection.h"

// ===========================================================================
//  A ADAPTER : valeurs de connexion
//  - kDsn      : nom de la source de données ODBC (fichier ~/.odbc.ini sur Mac)
//  - kUser     : utilisateur Oracle
//  - mot de passe : lu dans la variable d'environnement WF_DB_PASSWORD (jamais dans le code)
// ===========================================================================
static const char *kDsn      = "WaterFlowOracle";
static const char *kUser     = "wf";

// Ctor : on ajoute le driver ODBC une seule fois (Singleton)
Connection::Connection() {
    db = QSqlDatabase::addDatabase("QODBC");
}

// Dtor : ferme la connexion si elle est encore ouverte
Connection::~Connection() {
    if (db.isOpen())
        db.close();
}

// Meyers Singleton : l'instance est créée au premier appel
Connection& Connection::createInstance() {
    static Connection instance;
    return instance;
}

bool Connection::createConnection() {
    db.setDatabaseName(kDsn);
    db.setUserName(kUser);
    db.setPassword(qEnvironmentVariable("WF_DB_PASSWORD"));

    // Le client Oracle doit travailler en UTF-8, sinon les accents sont perdus (é -> e)
    if (!qEnvironmentVariableIsSet("NLS_LANG"))
        qputenv("NLS_LANG", "AMERICAN_AMERICA.AL32UTF8");

    if (db.open()) {
        qDebug() << "Connexion établie";
        return true;
    }

    qDebug() << "Échec de la connexion :" << db.lastError().text();
    return false;
}
