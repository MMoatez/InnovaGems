#include "employe.h"
#include<QString>
#include<QObject>
#include <iostream>
#include <QDebug>
#include<QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QPrinter>
#include <QSqlError>

using namespace std;
Employe::Employe(){
    ID=0;
    NOM="";
    PRENOM="";
    ADRESSE="";
    MAIL="" ;
    LOGIN="";
    PASSWORD="";
    QUESTION="";
    REPONSE="";
    ROLE="" ;

}
Employe::Employe(int ID,QString NOM ,QString PRENOM,QString ADRESSE ,QString MAIL ,QString LOGIN,QString PASSWORD ,QString QUESTION ,QString REPONSE ,QString ROLE,int TELEPHONE){

    this->ID=ID;
    this->NOM=NOM;
    this->PRENOM=PRENOM;
    this->ADRESSE = ADRESSE;
    this->MAIL=MAIL;
    this->LOGIN=LOGIN;
     this->PASSWORD=PASSWORD;
     this->QUESTION=QUESTION;
     this->REPONSE=REPONSE;
     this->ROLE=ROLE;
     this->TELEPHONE =TELEPHONE;
}
bool Employe::ajouter() {
    QSqlQuery query;
    query.prepare("INSERT INTO EMPLOYE(ID, NOM, PRENOM, ADRESSE, MAIL, TELEPHONE, LOGIN, PASSWORD, QUESTION, REPONSE, ROLE) "
                  "VALUES(:ID, :NOM, :PRENOM, :ADRESSE, :MAIL, :TELEPHONE, :LOGIN, :PASSWORD, :QUESTION, :REPONSE, :ROLE)");

    query.bindValue(":ID", ID);
    query.bindValue(":NOM", NOM);
    query.bindValue(":PRENOM", PRENOM);
    query.bindValue(":ADRESSE", ADRESSE);
    query.bindValue(":MAIL", MAIL);
    query.bindValue(":TELEPHONE", TELEPHONE);  // Corrected the case to match the query
    query.bindValue(":LOGIN", LOGIN);
    query.bindValue(":PASSWORD", PASSWORD);
    query.bindValue(":QUESTION", QUESTION);
    query.bindValue(":REPONSE", REPONSE);
    query.bindValue(":ROLE", ROLE);

    if (query.exec()) {
        // Query executed successfully
        return true;
    } else {
        // Query failed
        qDebug() << "Error in Employe::ajouter(): " << query.lastError().text();
        return false;
    }
}

QSqlQueryModel* Employe::afficher()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM EMPLOYE");
    model->setHeaderData(0,Qt::Horizontal,QObject::tr("TELEPHONE"));
        model->setHeaderData(1,Qt::Horizontal,QObject::tr("ID"));
        model->setHeaderData(2,Qt::Horizontal,QObject::tr("NOM"));
        model->setHeaderData(3,Qt::Horizontal,QObject::tr("PRENOM"));
        model->setHeaderData(4,Qt::Horizontal,QObject::tr("ADRESSE"));
        model->setHeaderData(5,Qt::Horizontal,QObject::tr("MAIL"));
        model->setHeaderData(6,Qt::Horizontal,QObject::tr("LOGIN"));
        model->setHeaderData(7,Qt::Horizontal,QObject::tr("PASSWORD"));
        model->setHeaderData(7,Qt::Horizontal,QObject::tr("QUESTION"));
        model->setHeaderData(7,Qt::Horizontal,QObject::tr("REPONSE"));
        model->setHeaderData(7,Qt::Horizontal,QObject::tr("ROLE"));
    return model;
}

bool Employe::supprimer(int ID){
QSqlQuery query;
query.prepare("Delete from EMPLOYE where ID=:ID");
query.bindValue(":ID",ID);
return query.exec();
}

bool Employe:: modifier(int ID , QString NOM, QString PRENOM ,QString ADRESSE  , QString MAIL ,QString LOGIN  ,QString PASSWORD  ,QString  QUESTION ,QString REPONSE  ,QString ROLE , int TELEPHONE )
{
    QSqlQuery query;


    query.prepare("UPDATE EMPLOYE SET  NOM=:NOM,PRENOM=:PRENOM,ADRESSE =:ADRESSE,MAIL=:MAIL,LOGIN=:LOGIN,PASSWORD=:PASSWORD,QUESTION=:QUESTION,REPONSE=:REPONSE,ROLE =:ROLE,TELEPHONE =:TELEPHONE WHERE ID =:ID");
    query.bindValue(":ID",ID);
    query.bindValue(":nom",NOM);
    query.bindValue(":prenom",PRENOM);
    query.bindValue(":ADRESSE",ADRESSE);
    query.bindValue(":MAIL",MAIL);
    query.bindValue(":TELEPHONE",TELEPHONE);
    query.bindValue(":LOGIN",LOGIN);
    query.bindValue(":PASSWORD",PASSWORD);
    query.bindValue(":QUESTION",QUESTION);
    query.bindValue(":REPONSE",REPONSE);
    query.bindValue(":ROLE",ROLE);

    return query.exec();
}
QSqlQueryModel* Employe::trierParNom()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM EMPLOYE ORDER BY NOM ");
    return model;
}
 QSqlQueryModel* Employe:: rechercherParID(int id,const QString& filter)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QString queryStr = QString("SELECT * FROM EMPLOYE WHERE ID = %1").arg(id);
    if (!filter.isEmpty()) {
           // Apply the filter to the query
           queryStr += " AND (NOM LIKE '%" + filter + "%' OR PRENOM LIKE '%" + filter + "%')";
       }

    model->setQuery(queryStr);
    return model;
}


bool Employe::employeeExists(QString id)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE ID = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;  // Return true if count is greater than 0 (employee exists), false otherwise
    } else {
        qDebug() << "Error in Employe::employeeExists: " << query.lastError().text();
        // Handle the error as needed, e.g., return false or display an error message
        return false;
    }
}


bool Employe::verifyUser(QString enteredId, QString enteredResponse) const {
    QSqlQueryModel* model = new QSqlQueryModel();

    // Construct the query to check for the user by ID and response
    QString queryStr = QString("SELECT * FROM EMPLOYE WHERE ID = %1 AND REPONSE = '%2'")
                           .arg(enteredId.toInt())
                           .arg(enteredResponse);

    model->setQuery(queryStr);

    // Check if any rows are returned by the query
    bool userExists = model->rowCount() > 0;

    // Clean up the memory allocated for the QSqlQueryModel
    delete model;

    return userExists;
}

int Employe::getAccess(const QString &nom, const QString &mot_de_passe)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM EMPLOYE WHERE NOM = :nom AND LOGIN = :mot_de_passe");
    query.bindValue(":nom", nom);
    query.bindValue(":mot_de_passe", mot_de_passe);

    if (query.exec() && query.next()) {
        return 1;


    } else {
        // If no record is found, the credentials are invalid
        return 0;
    }
 }
QChartView* Employe::stat() {
    int withEmailCount = 0;    // Count of employees with email
    int withoutEmailCount = 0; // Count of employees without email

    QSqlQuery query;

    // Count employees with email
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE MAIL is not null");
    query.exec();
    if (query.next()) {
        withEmailCount = query.value(0).toInt();
    }

    // Count employees without email
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE MAIL IS NULL OR MAIL = ''");
    query.exec();
    if (query.next()) {
        withoutEmailCount = query.value(0).toInt();
    }

    qDebug() << "With Email: " << withEmailCount << ", Without Email: " << withoutEmailCount;

    QPieSeries *series = new QPieSeries();
    series->append("With Email", withEmailCount);
    series->append("Without Email", withoutEmailCount);

    QPieSlice *slice = series->slices().at(0);
    slice->setExploded(true);
    slice->setColor("#f37b78");

    QPieSlice *slice2 = series->slices().at(1);
    slice2->setColor("#663333");

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Email Statistics");

    series->setLabelsVisible();

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->chart()->setAnimationOptions(QChart::AllAnimations);
    chartView->chart()->legend()->hide();
    chartView->resize(1000, 500);

    return chartView;
}
