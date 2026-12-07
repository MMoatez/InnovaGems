#ifndef ATELIER_H
#define ATELIER_H

#include <iostream>
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDate>

using namespace std;

class Atelier
{
private:
    QString ID_EQUIPEMENT;
    QString NOM_EQUIPEMENT;
    QString ETAT;
    QString DISPONIBILITE;
    QString COUT;
    QDate DATE_DERNIERE_MAINTENANCE;
    //reservation
    QDate DATE_DEBUT_RESERVATION;
    QDate DATE_FIN_RESERVATION;
    QString EMAIL;
public:
    Atelier();
    Atelier(QString, QString, QString, QString, QString, QDate);

    //set
    void setID_EQUIPEMENT(QString);
    void setNOM_EQUIPEMENT(QString);
    void setETAT(QString);
    void setDISPONIBILITE(QString);
    void setCOUT(QString);
    void setDATE_DERNIERE_MAINTENANCE(QDate);
    //get
    QString getID_EQUIPEMENT();
    QString getNOM_EQUIPEMENT();
    QString getETAT();
    QString getDISPONIBILITE();
    QString getCOUT();
    QDate getDATE_DERNIERE_MAINTENANCE();

    bool ajouter();
    QSqlQueryModel* afficher();
    bool modifier(QString ID_EQUIPEMENT,QString NOM_EQUIPEMENT, QString ETAT,QString DISPONIBILITE, QString COUT, QDate DATE_DERNIERE_MAINTENANCE);
    bool supprimer(QString);
    bool rechercher(QString);
    //tri
    QSqlQueryModel* trierParID();
    QSqlQueryModel* trierParNom();
    QSqlQueryModel* trierParCout();

    //pdf
    QString PDFDetailsAtelier();
    //statistique
    double calculerDisponibiliteMoyenne();

    //reservation
    void setDATE_DEBUT_RESERVATION(QDate DATE_DEBUT_RESERVATION) { this->DATE_DEBUT_RESERVATION = DATE_DEBUT_RESERVATION; }
    void setDATE_FIN_RESERVATION(QDate DATE_FIN_RESERVATION) { this->DATE_FIN_RESERVATION = DATE_FIN_RESERVATION; }
    void setEMAIL(QString EMAIL)  { this->EMAIL = EMAIL;}

    QDate getDATE_DEBUT_RESERVATION() { return DATE_DEBUT_RESERVATION; }
    QDate getDATE_FIN_RESERVATION() { return DATE_FIN_RESERVATION; }
    QString getEMAIL() { return EMAIL; }

    bool reserver(QString ID_EQUIPEMENT, QDate DATE_DEBUT_RESERVATION,QDate DATE_FIN_RESERVATION, QString EMAIL );

};

#endif // ATELIER_H
