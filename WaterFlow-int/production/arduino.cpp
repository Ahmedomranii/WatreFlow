#include "arduino.h"
#include <QDebug>

Arduino::Arduino() : serial(new QSerialPort) {}

Arduino::~Arduino() {
    close_arduino();
    delete serial;
}

int Arduino::connect_arduino() {
    if (serial->isOpen())
        return 0;
    arduino_port_name.clear();
    const auto ports = QSerialPortInfo::availablePorts();

    // 1) carte Arduino Uno reconnue par ses identifiants (comme dans l'atelier)
    for (const QSerialPortInfo &info : ports) {
        if (info.portName().startsWith("tty."))   // sur Mac on utilise le port « cu. »
            continue;
        if (info.hasVendorIdentifier() && info.hasProductIdentifier() &&
            info.vendorIdentifier() == arduino_uno_vendor_id &&
            info.productIdentifier() == arduino_uno_product_id) {
            arduino_port_name = info.portName();
            break;
        }
    }
    // 2) solution de secours pour les cartes compatibles : nom du port USB sur Mac
    if (arduino_port_name.isEmpty()) {
        for (const QSerialPortInfo &info : ports) {
            if (info.portName().startsWith("cu.usbmodem") || info.portName().startsWith("cu.usbserial")) {
                arduino_port_name = info.portName();
                break;
            }
        }
    }
    qDebug() << "Port Arduino :" << arduino_port_name;
    if (arduino_port_name.isEmpty())
        return -1;

    serial->setPortName(arduino_port_name);
    if (!serial->open(QIODevice::ReadWrite))
        return 1;
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    return 0;
}

int Arduino::close_arduino() {
    if (!serial->isOpen())
        return 1;
    serial->close();
    return 0;
}

void Arduino::write_to_arduino(const QByteArray &d) {
    if (serial->isWritable())
        serial->write(d);
    else
        qDebug() << "Écriture impossible sur le port série";
}

QByteArray Arduino::read_from_arduino() {
    // les données arrivent par morceaux : on attend la ligne entière
    if (serial->canReadLine())
        return serial->readLine();
    return QByteArray();
}

QSerialPort *Arduino::getserial() {
    return serial;
}

QString Arduino::getarduino_port_name() const {
    return arduino_port_name;
}
