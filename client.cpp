#include "client.h"
#include <QSqlQuery>
#include <QString>
#include <QSqlQueryModel>
#include <QObject>

#include <QSqlRecord>
#include <QDebug>

client::client()
{
    CIN="";
    nom="";
    prenom="";
    adresse="";
    adresse_mail="";
    num_tel="";
    date_inscrit="";
    age="";


}


client::client(QString CIN,QString nom,QString prenom,QString adresse,QString adresse_mail,QString num_tel,QString date_inscrit,QString age)
{
    this->CIN=CIN;
    this->nom=nom;
    this->prenom=prenom;
    this->adresse=adresse;
    this->adresse_mail=adresse_mail;
    this->num_tel=num_tel;
    this->date_inscrit=date_inscrit;
    this->age=age;

}


QString client::getcin(){return CIN;}
QString client::getnom(){return  nom;}
QString client::getprenom(){return prenom;}
QString client::getadresse(){return adresse;}
QString client::getadresse_mail(){return adresse_mail;};
QString client::getnum_tel(){return num_tel;}
QString client::getdate_inscrit(){return  date_inscrit;}
QString client::getage(){return  age;}

void client::setcin(QString CIN){this->CIN=CIN;}
void client::setnom(QString nom){this->nom=nom;}
void client::setprenom(QString prenom){this->prenom=prenom;}
void client::setadresse(QString adresse){this->adresse=adresse;}
void client::setadresse_mail(QString adresse_mail){this->adresse_mail=adresse_mail;}
void client::setnum_tel(QString num_tel){this->num_tel=num_tel;}
void client::setdate_inscrit(QString date_inscrit){this->date_inscrit=date_inscrit;}
void client::setage(QString age){this->age=age;}

bool client::ajouter()
{


    QSqlQuery query;

          query.prepare("INSERT INTO CLIENT (CIN,nom,prenom,adresse,adresse_mail,num_tel,age) "
                        "VALUES (:CIN,:nom,:prenom,:adresse,:adresse_mail,:num_tel,:age)");

         query.bindValue(":CIN",CIN);
          query.bindValue(":nom",nom);
          query.bindValue(":prenom",prenom);
          query.bindValue(":adresse",adresse);
          query.bindValue(":adresse_mail",adresse_mail);

          query.bindValue(":num_tel", num_tel);
          query.bindValue(":age", age);
         // query.bindValue(":date_inscrit", date_inscrit);


     return query.exec();
}



bool client::supprimer(QString CIN)
{


    QSqlQuery query;
       //QString cin_string=QString::number(CIN);

       query.prepare("Delete from CLIENT where CIN= :CIN");
        query.bindValue(":CIN", CIN);
       return query.exec();



}
QSqlQueryModel* client::afficher()
{
    QSqlQueryModel* model=new QSqlQueryModel();


    model->setQuery("SELECT * FROM CLIENT ");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("CIN"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOM"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("PRENOM"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("ADRESSE"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("ADRESSE_MAIL"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("NUM_TEL"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr("DATE_INSCRIT"));
    model->setHeaderData(7, Qt::Horizontal, QObject::tr("ID_EMPLOYER"));
    model->setHeaderData(8, Qt::Horizontal, QObject::tr("AGE"));



    return model;
}


bool client::rech(QString CIN)
{

    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENT WHERE CIN = :CIN");
    query.bindValue(":CIN", CIN);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0; // Si count > 0, cin existe
    }

    return false;
}









bool client::modifer(QString CIN, QString nom,QString prenom,QString adresse,QString adresse_mail,QString num_tel, QString age)
{ QSqlQuery query;
   // QString cin_string=QString::number(CIN);
  //  QString tel_string=QString::number(num_tel);



    query.prepare("UPDATE CLIENT SET CIN= :CIN,nom = :nom, prenom = :prenom,adresse = :adresse,adresse_mail = :adresse_mail,num_tel= :num_tel,age= :age  WHERE CIN=:CIN");

    query.bindValue(":CIN", CIN);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":adresse_mail", adresse_mail);
    query.bindValue(":num_tel", num_tel);
    query.bindValue(":age", age);
    return query.exec();
}





QSqlQueryModel * client::recherche(QString CIN)
     {
         QSqlQuery query;
      //   QString cin_string=QString::number(CIN);

         query.prepare("select * from Client where CIN=:CIN");
         query.bindValue(":CIN",CIN);
         query.exec();
         QSqlQueryModel *model= new QSqlQueryModel;
         model->setQuery(query);


        return model;
}


QSqlQueryModel *client::tri()
{
              QSqlQuery * q = new  QSqlQuery ();
                     QSqlQueryModel * model = new  QSqlQueryModel ();
                     q->prepare("SELECT * FROM client order by CIN ");
                     q->exec();
                     model->setQuery(*q);
                     return model;
}


QSqlQueryModel *client::trierClientParNom()
{

    QSqlQuery * q = new  QSqlQuery ();
           QSqlQueryModel * model = new  QSqlQueryModel ();
           q->prepare("SELECT * FROM client order by nom ASC");
           q->exec();
           model->setQuery(*q);
           return model;
}


QSqlQueryModel * client::trierClientParAdresse()
{

    QSqlQuery * q = new  QSqlQuery ();
           QSqlQueryModel * model = new  QSqlQueryModel ();
           q->prepare("SELECT * FROM client order by adresse ASC");
           q->exec();
           model->setQuery(*q);
           return model;
}

QString client::cherche(QString CIN)
{
    QSqlQuery *query = new QSqlQuery;
    query->prepare("select * from Client where CIN like '%" + CIN + "%';");
    query->exec();

    // Assuming you are interested in the first result, adjust as needed
    if (query->next()) {
        QString foundcin = query->value("CIN").toString();
        return foundcin;
    }

    // Return an empty string if no match is found
    return QString();}

bool client::fidele(const QString &DATE_INSCRIT)
{

    QDate currentDate = QDate::currentDate();
    QDate dateinscrit = QDate::fromString(DATE_INSCRIT, "dd");
 //   QDate dateinscrit = QDate::fromString(DATE_INSCRIT, "yyyy-MM-dd");

    qDebug() << "aaaa: " << dateinscrit;
    qDebug() << "DATE_INSCRIT (après conversion en QDate) : " << dateinscrit.toString("yyyy-MM-dd");


    // Vérifiez si la conversion de la chaîne en QDate est réussie et si la différence en jours est supérieure ou égale à 5 jours
    return ( dateinscrit.isValid() ) && ( currentDate.daysTo(dateinscrit) < 5 );// <5



 /*   QDate currentDate = QDate::currentDate();
       QDate dateinscrit = QDate::fromString(DATE_INSCRIT, "yyyy-MM-dd");

       qDebug() << "Current Date:" << currentDate.toString("yyyy-MM-dd");
       qDebug() << "Date Inscrit:" << dateinscrit.toString("yyyy-MM-dd");

       int difference = currentDate.daysTo(dateinscrit);
       qDebug() << "Difference in days:" << difference;

       if (difference>=5)
           return true;
       else
           return false;*/
}



