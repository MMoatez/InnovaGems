#include "atelier.h"
#include <QSqlQuery>
#include <QString>
#include <QSqlQueryModel>
#include <QObject>
#include <QSqlRecord>
#include <QDebug>
#include <QSqlError>


Atelier::Atelier()
{

}


// Modifiez le constructeur pour convertir QString en QDate
Atelier::Atelier(QString ID_EQUIPEMENT, QString NOM_EQUIPEMENT, QString ETAT, QString DISPONIBILITE, QString COUT, QDate DATE_DERNIERE_MAINTENANCE)
{
    this->ID_EQUIPEMENT = ID_EQUIPEMENT;
    this->NOM_EQUIPEMENT = NOM_EQUIPEMENT;
    this->ETAT = ETAT;
    this->DISPONIBILITE = DISPONIBILITE;
    this->COUT = COUT;
    this->DATE_DERNIERE_MAINTENANCE = DATE_DERNIERE_MAINTENANCE;
}


//get
QString Atelier::getID_EQUIPEMENT(){return ID_EQUIPEMENT;}
QString Atelier::getNOM_EQUIPEMENT(){return  NOM_EQUIPEMENT;}
QString Atelier::getETAT(){return  ETAT;}
QString Atelier::getDISPONIBILITE(){return  DISPONIBILITE;}
QString Atelier::getCOUT(){return  COUT;}
QDate Atelier::getDATE_DERNIERE_MAINTENANCE(){return  DATE_DERNIERE_MAINTENANCE;}

//set
void Atelier::setID_EQUIPEMENT(QString ID_EQUIPEMENT){this->ID_EQUIPEMENT=ID_EQUIPEMENT;}
void Atelier::setNOM_EQUIPEMENT(QString NOM_EQUIPEMENT){this->NOM_EQUIPEMENT=NOM_EQUIPEMENT;}
void Atelier::setETAT(QString ETAT){this->ETAT=ETAT;}
void Atelier::setDISPONIBILITE(QString DISPONIBILITE){this->DISPONIBILITE=DISPONIBILITE;}
void Atelier::setCOUT(QString COUT){this->COUT=COUT;}
void Atelier::setDATE_DERNIERE_MAINTENANCE(QDate DATE_DERNIERE_MAINTENANCE){this->DATE_DERNIERE_MAINTENANCE=DATE_DERNIERE_MAINTENANCE;}


bool Atelier::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO ATELIEREQUIPEMENT (ID_EQUIPEMENT, NOM_EQUIPEMENT, ETAT, DISPONIBILITE, COUT, DATE_DERNIERE_MAINTENANCE) "
                  "VALUES (:ID_EQUIPEMENT, :NOM_EQUIPEMENT, :ETAT, :DISPONIBILITE, :COUT, :DATE_DERNIERE_MAINTENANCE)");

    query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);
    query.bindValue(":NOM_EQUIPEMENT", NOM_EQUIPEMENT);
    query.bindValue(":ETAT", ETAT);
    query.bindValue(":DISPONIBILITE", DISPONIBILITE);
    query.bindValue(":COUT", COUT);
    query.bindValue(":DATE_DERNIERE_MAINTENANCE", DATE_DERNIERE_MAINTENANCE.toString(Qt::ISODate));

    return query.exec();
}




bool Atelier::supprimer(QString ID_EQUIPEMENT)
{


    QSqlQuery query;
    query.prepare("Delete FROM ATELIEREQUIPEMENT WHERE ID_EQUIPEMENT= :ID_EQUIPEMENT");
    query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);
    return query.exec();

}

QSqlQueryModel* Atelier::afficher()
{
    QSqlQueryModel* model=new QSqlQueryModel();

    model->setQuery("SELECT ID_EQUIPEMENT, NOM_EQUIPEMENT, ETAT, DISPONIBILITE, COUT, DATE_DERNIERE_MAINTENANCE FROM ATELIEREQUIPEMENT");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID_EQUIPEMENT"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOM_EQUIPEMENT"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("ETAT"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("DISPONIBILITE"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("COUT"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("DATE_DERNIERE_MAINTENANCE"));


    return model;
}

bool Atelier::rechercher(QString ID_EQUIPEMENT)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM ATELIEREQUIPEMENT WHERE ID_EQUIPEMENT = :ID_EQUIPEMENT");
    query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);

    if (query.exec() && query.next()) {
        return true; // ID_EQUIPEMENT existe
    }

    // ID_EQUIPEMENT pas trouvé
    return false;
}

bool Atelier::modifier(QString ID_EQUIPEMENT, QString NOM_EQUIPEMENT, QString ETAT, QString DISPONIBILITE, QString COUT, QDate DATE_DERNIERE_MAINTENANCE)
{
    QSqlQuery query;
    query.prepare("UPDATE ATELIEREQUIPEMENT SET NOM_EQUIPEMENT = :NOM_EQUIPEMENT, ETAT = :ETAT, DISPONIBILITE = :DISPONIBILITE, COUT = :COUT, DATE_DERNIERE_MAINTENANCE = :DATE_DERNIERE_MAINTENANCE WHERE ID_EQUIPEMENT = :ID_EQUIPEMENT");

    query.bindValue(":NOM_EQUIPEMENT", NOM_EQUIPEMENT);
    query.bindValue(":ETAT", ETAT);
    query.bindValue(":DISPONIBILITE", DISPONIBILITE);
    query.bindValue(":COUT", COUT);
    query.bindValue(":DATE_DERNIERE_MAINTENANCE", DATE_DERNIERE_MAINTENANCE);
    query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);

    return query.exec();
}

//tri
QSqlQueryModel* Atelier::trierParID()
{
    QSqlQueryModel* model=new QSqlQueryModel();
    model->setQuery("SELECT * FROM ATELIEREQUIPEMENT ORDER BY ID_EQUIPEMENT ASC");
    return model;
}

QSqlQueryModel* Atelier::trierParNom()
{
    QSqlQueryModel* model=new QSqlQueryModel();
    model->setQuery("SELECT * FROM ATELIEREQUIPEMENT ORDER BY NOM_EQUIPEMENT ASC");
    return model;
}

QSqlQueryModel* Atelier::trierParCout()
{
    QSqlQueryModel* model=new QSqlQueryModel();
    model->setQuery("SELECT * FROM ATELIEREQUIPEMENT ORDER BY COUT ASC");
    return model;
}

QString Atelier::PDFDetailsAtelier()
{
    QSqlQuery query;
    query.prepare("SELECT * FROM ATELIEREQUIPEMENT");
    if (query.exec())
    {
        QString details;
        while (query.next())
        {
            details += "ID_EQUIPEMENT: " + query.value(0).toString() + "\n";
            details += "NOM_EQUIPEMENT: " + query.value(1).toString() + "\n";
            details += "ETAT: " + query.value(2).toString() + "\n";
            details += "DISPONIBILITE: " + query.value(3).toString() + "\n";
            details += "COUT: " + query.value(4).toString() + "\n";
            details += "DATE_DERNIERE_MAINTENANCE: " + query.value(5).toString() + "\n";
            details += "------------------------------------\n";
        }
        return details;
    }
    return "";
}


//statistique
double Atelier::calculerDisponibiliteMoyenne()
{
    QSqlQuery query;
    query.prepare("SELECT AVG(CASE WHEN DISPONIBILITE = 'oui' THEN 1 ELSE 0 END) AS MoyenneDisponibilite FROM ATELIEREQUIPEMENT");

    if (query.exec())
    {
        if (query.next())
        {
            double moyenneDisponibilite = query.value("MoyenneDisponibilite").toDouble();
            return moyenneDisponibilite;
        } else
        {
            return -1.0;
        }
    }
    return -1.0;
}

//reservation

bool Atelier::reserver(QString ID_EQUIPEMENT, QDate DATE_DEBUT_RESERVATION, QDate DATE_FIN_RESERVATION, QString EMAIL ) {
    QSqlQuery query;
    query.prepare("SELECT DISPONIBILITE FROM ATELIEREQUIPEMENT WHERE ID_EQUIPEMENT = :ID_EQUIPEMENT");
    query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);

    if (query.exec() && query.next()) {
        QString disponibilite = query.value(0).toString();
        if (disponibilite.toLower() == "oui") {
            // equipement dispo, reservation
            query.prepare("UPDATE ATELIEREQUIPEMENT SET DISPONIBILITE = 'non', DATE_DEBUT_RESERVATION = :DATE_DEBUT_RESERVATION, DATE_FIN_RESERVATION = :DATE_FIN_RESERVATION, EMAIL = :EMAIL WHERE ID_EQUIPEMENT = :ID_EQUIPEMENT");
            query.bindValue(":DATE_DEBUT_RESERVATION", DATE_DEBUT_RESERVATION.toString(Qt::ISODate));
            query.bindValue(":DATE_FIN_RESERVATION", DATE_FIN_RESERVATION.toString(Qt::ISODate));
            query.bindValue(":ID_EQUIPEMENT", ID_EQUIPEMENT);
            query.bindValue(":EMAIL", EMAIL);

            if (query.exec()) {
                // reservation reussie
                return true;
            }
        }
    }
    // Réservation échouée
    return false;
}



