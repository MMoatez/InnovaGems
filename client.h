#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDate>

using namespace std;
/*
class date
{
public:
    date();
    date(int,int,int);
    int jj;
    int mm;
    int aa;
};
*/

class client
{

public:
  client();
  client(QString,QString,QString,QString,QString,QString,QString,QString);
  QString getcin();
  QString getnom();
  QString getprenom();
  QString getadresse();
  QString getadresse_mail();
  QString getnum_tel();
  QString getdate_inscrit();
  QString getage();


  void setcin(QString);
  void setnom(QString);
  void setprenom(QString);
  void setadresse(QString);
  void setadresse_mail(QString);
  void setnum_tel(QString);
  void setdate_inscrit(QString);
  void setage(QString);


  bool ajouter();
  QSqlQueryModel* afficher();
  bool supprimer(QString);
  bool modifer(QString,QString,QString,QString,QString,QString,QString);
  bool rech(QString);

QString cherche(QString CIN);
bool fidele(const QString &DATE_INSCRIT);


  QSqlQueryModel* recherche(QString);
  QSqlQueryModel * tri();


  QSqlQueryModel * trierClientParNom();
  QSqlQueryModel * trierClientParAdresse();

private:
  QString CIN;
  QString nom,prenom,adresse,adresse_mail,age;
  QString num_tel;

  QString date_inscrit;






};

#endif // CLIENT_H
