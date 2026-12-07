#include "arduino.h"
#include <QDebug>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlDatabase>
#include <QObject>
arduino::arduino()
{
   data="";
   arduino_port_name="";
   arduino_is_available=false;
   serial= new QSerialPort;

}
QString arduino::getarduino_port_name()
{
    return arduino_port_name;
}

QSerialPort*arduino::getserial()
{
    return serial;
}
int arduino::connect_arduino()
{
    foreach (const QSerialPortInfo &serial_port_info, QSerialPortInfo::availablePorts()){
        if (serial_port_info.hasVendorIdentifier() && serial_port_info.hasProductIdentifier())
        {
            if(serial_port_info.vendorIdentifier() == arduino_uno_vendor_id && serial_port_info.productIdentifier()== arduino_uno_producy_id)

         {
        arduino_is_available=true;
        arduino_port_name=serial_port_info.portName();
        }}}
        qDebug()<<"arduino_port_name is :"<< arduino_port_name;
        if(arduino_is_available){
            serial->setPortName(arduino_port_name);
            if (serial->open(QSerialPort::ReadWrite)){
               serial->setBaudRate(QSerialPort::Baud9600);
               serial->setDataBits(QSerialPort::Data8);
               serial->setParity(QSerialPort::NoParity);
               serial->setStopBits(QSerialPort::OneStop);
               serial->setFlowControl(QSerialPort::NoFlowControl);
               return 0;
            }return 1 ;
        }



    return -1 ;



    }

QString arduino::modifierQuantite(int id_article, QString quantite) {
    // Assuming you have a database connection named 'database'

    // Check if the article with the given ID exists
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT * FROM inventaire WHERE id_article = :id_article");
    checkQuery.bindValue(":id_article", id_article);

    if (!checkQuery.exec()) {
        // Handle the database error
        return "Database error";
    }

    if (checkQuery.next()) {
        // Article with the given ID exists, proceed to update the quantity
        int currentQuantity = checkQuery.value("quantite_article").toInt();
        int newQuantity = currentQuantity + quantite.toInt();

        // Update the quantity in the database
        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE inventaire SET quantite_article = :newQuantity WHERE id_article = :id_article");
        updateQuery.bindValue(":id_article", id_article);
        updateQuery.bindValue(":newQuantity", newQuantity);

        if (!updateQuery.exec()) {
            // Handle the database error during the update
            return "Update error";
        }

        // Fetch the name of the article for the return string
        QString articleName = checkQuery.value("nom_article").toString();

        // Return the result in the specified format
        return QString("%1,%2").arg(articleName).arg(newQuantity);
    } else {
        // Article with the given ID does not exist
        return "0";
    }
}


int arduino::close_arduino()
{
    if(serial->isOpen())
    {
        serial->close();
        return 0;
    }
    return 1;
}


QByteArray arduino::read_from_arduino()
{
   if(serial->isReadable()){
       data = serial->readAll() ;
        return data;
   }
}


int arduino::write_to_arduino(QByteArray d )
{
    if (serial->isWritable())
    {
        serial->write(d);
    }
    else
        qDebug()<<"error en ecriture";
}
int arduino::write_to_arduinoInc( QByteArray d)

{

    if (serial->isOpen() && serial->isWritable())
       {
           qint64 bytesWritten = serial->write(d);
           if (bytesWritten == -1)
           {
               qDebug() << "Erreur lors de l'écriture sur le port série : " << serial->errorString();
               return -1;  // Indication d'une erreur d'écriture
           }
           else
           {
               qDebug() << "Écriture réussie : " << bytesWritten << " octets écrits.";
               return bytesWritten;  // Nombre d'octets écrits
           }
       }
       else
       {
           if (!serial->isOpen())
           {
               qDebug() << "Le port série n'est pas ouvert.";
           }
           else if (!serial->isWritable())
           {
               qDebug() << "Le port série n'est pas prêt à écrire.";
           }

           return -1;  // Indication d'une erreur d'écriture
       }

}


