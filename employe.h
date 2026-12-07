#ifndef EMPLOYE_H
#define EMPLOYE_H
#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include<QString>
#include <QSqlQuery>
#include<QSqlQueryModel>
#include<iostream>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QGridLayout>
#include <QtCharts>
#include <QChartView>
#include <QBarSet>
#include <QBarSeries>
#include <QPieSlice>
using namespace std;
class EmployeData;

class Employe
{

 public:
    Employe();
    Employe(int,QString,QString,QString,QString,QString,QString,QString,QString,QString,int);

    //virtual ~Employe();
    int ID;
    QString NOM;
    QString PRENOM;
    QString ADRESSE;
    QString MAIL ;
int TELEPHONE;
     QString LOGIN ;
     QString PASSWORD ;
     QString QUESTION ;
     QString REPONSE ;
     QString ROLE ;

     std::vector<Employe> employeesList;
    int  Getid() { return ID; }
    void Setid(int id_em) { ID = id_em; }
    QString Getnom() { return NOM; }
    void Setnom(QString nom_em) { NOM = nom_em; }
    QString Getprenom () { return PRENOM; }
    void Setprenom(QString prenom_em) { PRENOM=prenom_em; }
    QString Getadresse () { return ADRESSE; }
    void Setadresse (QString adr) { ADRESSE = adr; }
    QString Getmail() { return MAIL; }
    void Setmail(QString mail_em) { MAIL= mail_em; }
    int Gettel() { return TELEPHONE; }
    void Settel(int tel_em) { TELEPHONE = tel_em; }
    QString Getlogin() { return LOGIN; }
    void Setlogin(QString log) { LOGIN=log; }
    QString Getpassword() { return PASSWORD; }
    void Setpassword(QString pass_em) { PASSWORD= pass_em; }
    QString Getquestion() { return QUESTION; }
    void Setquestion(QString ques) { QUESTION= ques; }
    QString Getreponse() { return REPONSE; }
    void Setreponse (QString rep) { REPONSE= rep; }
    QString Getrole() { return ROLE; }
    void Setrole(QString rol) { ROLE= rol; }
    //crud
    bool ajouter();
    QSqlQueryModel* afficher();
    bool supprimer(int);
    bool modifier(int ID, QString NOM, QString PRENOM,QString  ADRESSE, QString MAIL,QString LOGIN ,QString PASSWORD,QString QUESTION,QString REPONSE,QString ROLE, int TELEPHONE );
    QSqlQueryModel* trierParNom();
     QSqlQueryModel* rechercherParID(int id,const QString& filter="");
     void  telechargerPDF();
     static int getTotalEmployeeCount();
     static double getAverageAge();
     int getAccess(const QString &nom, const QString &mot_de_passe);
bool  verifyUser(QString enteredId, QString enteredResponse) const;
QChartView *stat();
bool  employeeExists(QString id) ;

};
#endif // EMPLOYE_H





