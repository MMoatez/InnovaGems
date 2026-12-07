#ifndef ARDUINO_H
#define ARDUINO_H
#include "QtSerialPort/QSerialPort"
#include "QtSerialPort/qserialportinfo.h"
#include<QDebug>
#include<QSqlQueryModel>




class arduino
{
public:

    arduino();
    int connect_arduino();
    QString getarduino_port_name();
    QSerialPort* getserial();
    int close_arduino();
    int write_to_arduino(QByteArray);
    QByteArray read_from_arduino();
  //  QSerialPort* getserial(){return serial;};
  //  QString getarduino_port_name(){return arduino_port_name;};
    QString modifierQuantite(int id_article, QString quantite);
    int write_to_arduinoInc( QByteArray d);
    QSerialPort* getSerialPort() { return serial; }

   // QSqlQueryModel * afficher() ;

public:
    QSerialPort *serial;
    static const quint16 arduino_uno_vendor_id = 9025;
    static const quint16 arduino_uno_product_id = 67;

       static const quint16 arduino_uno_producy_id=67;
    QString arduino_port_name;
    bool arduino_is_available;
    QByteArray data ;


};




#endif // ARDUINO_H
