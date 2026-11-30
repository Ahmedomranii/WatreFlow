#ifndef ARDUINO_H
#define ARDUINO_H

#include <QByteArray>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QString>

// Classe Arduino (même organisation que l'atelier) : s'occupe SEULEMENT de la
// liaison série avec la carte. La logique de la cuve est dans la classe Cuve.
class Arduino {
public:
    Arduino();
    ~Arduino();

    int connect_arduino();                     // 0 : connecté, 1 : trouvé mais non ouvert, -1 : introuvable
    int close_arduino();                       // 0 : fermé, 1 : le port n'était pas ouvert
    void write_to_arduino(const QByteArray &d); // Qt -> Arduino
    QByteArray read_from_arduino();            // Arduino -> Qt : une ligne complète, sinon vide
    QSerialPort *getserial();                  // accesseur (pour connecter readyRead)
    QString getarduino_port_name() const;

    Arduino(const Arduino &) = delete;
    Arduino &operator=(const Arduino &) = delete;

private:
    QSerialPort *serial;
    static const quint16 arduino_uno_vendor_id = 9025;
    static const quint16 arduino_uno_product_id = 67;
    QString arduino_port_name;
};

#endif // ARDUINO_H
