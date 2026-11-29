#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>
#include <QDebug>
#include <QSqlError>

/* Classe Connection (Singleton de Meyers) -- identique à celle de l'atelier.
 * Une seule connexion Oracle (QODBC) est partagée par toute l'application.
 * Utilisation (voir main.cpp) :
 *      Connection &c = Connection::createInstance();
 *      bool ok = c.createConnection();
 */
class Connection {
public:
    static Connection& createInstance(); // retourne l'instance unique
    bool createConnection();             // configure et ouvre la base

private:
    QSqlDatabase db;

    Connection();
    ~Connection();
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
};

#endif // CONNECTION_H
