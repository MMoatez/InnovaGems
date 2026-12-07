#include "fournisseurs.h"

fournisseurs::fournisseurs(){

}
fournisseurs::fournisseurs(int idfournisseurs,QString nom,QString prenom,QString mail,int tel,QString dateachat,QString sexe)
{   this->idfournisseurs= idfournisseurs;    this->nom = nom;this->prenom = prenom;    this->mail= mail;  this->tel= tel;    this->dateachat= dateachat;this->sexe=sexe;}

bool fournisseurs::ajouterFournisseurs()
{
QSqlQuery query;
    //QString id= QString::number(ID);
    query.prepare("INSERT INTO fournisseurs (idfournisseurs,nom,prenom,mail,tel,dateachat,sexe) "
                        "VALUES (:idfournisseurs,:nom,:prenom,:mail,:tel,:dateachat,:sexe)");
    query.bindValue(":idfournisseurs",idfournisseurs);
    query.bindValue(":nom",nom);
    query.bindValue(":prenom",prenom);
    query.bindValue(":mail",mail);
    query.bindValue(":tel",tel);
    query.bindValue(":dateachat",dateachat);
    query.bindValue(":sexe",sexe);
    return    query.exec();
}

QSqlQueryModel* fournisseurs::AfficherFournisseurs()
{
    QSqlQuery query;

    QSqlQueryModel* model = new QSqlQueryModel();

    model->setQuery("Select * from fournisseurs");
       model->setHeaderData(0, Qt::Horizontal, "ID Fournisseur");
        model->setHeaderData(1, Qt::Horizontal, "Nom ");
        model->setHeaderData(2, Qt::Horizontal, "Prenom ");
          model->setHeaderData(3, Qt::Horizontal, "mail ");
            model->setHeaderData(4, Qt::Horizontal, "tel");
            model->setHeaderData(5, Qt::Horizontal, "date achat");
    return  model;
}

QSqlQueryModel* fournisseurs::trieparid()
{
    QSqlQuery query;

    QSqlQueryModel* model = new QSqlQueryModel();

    model->setQuery("Select * from fournisseurs ORDER BY idfournisseurs");
       model->setHeaderData(0, Qt::Horizontal, "ID Fournisseur");
        model->setHeaderData(1, Qt::Horizontal, "Nom ");
        model->setHeaderData(2, Qt::Horizontal, "Prenom ");
          model->setHeaderData(3, Qt::Horizontal, "mail ");
            model->setHeaderData(4, Qt::Horizontal, "tel");
            model->setHeaderData(5, Qt::Horizontal, "date achat");
    return  model;
}

QSqlQueryModel* fournisseurs::trieparnom()
{
    QSqlQuery query;

    QSqlQueryModel* model = new QSqlQueryModel();

    model->setQuery("Select * from fournisseurs ORDER BY nom");
       model->setHeaderData(0, Qt::Horizontal, "ID Fournisseur");
        model->setHeaderData(1, Qt::Horizontal, "Nom ");
        model->setHeaderData(2, Qt::Horizontal, "Prenom ");
          model->setHeaderData(3, Qt::Horizontal, "mail ");
            model->setHeaderData(4, Qt::Horizontal, "tel");
            model->setHeaderData(5, Qt::Horizontal, "date achat");
    return  model;
}

QSqlQueryModel* fournisseurs::trieparprenom()
{
    QSqlQuery query;

    QSqlQueryModel* model = new QSqlQueryModel();

    model->setQuery("Select * from fournisseurs ORDER BY prenom");
       model->setHeaderData(0, Qt::Horizontal, "ID Fournisseur");
        model->setHeaderData(1, Qt::Horizontal, "Nom ");
        model->setHeaderData(2, Qt::Horizontal, "Prenom ");
          model->setHeaderData(3, Qt::Horizontal, "mail ");
            model->setHeaderData(4, Qt::Horizontal, "tel");
            model->setHeaderData(5, Qt::Horizontal, "date achat");
    return  model;
}
bool fournisseurs::ModifierFournisseurs(int idfournisseurs,QString nom,QString prenom,QString mail,int tel,QString dateachat)
{

    QSqlQuery query;
    query.prepare("UPDATE fournisseurs SET nom= :nom, prenom= :prenom, mail= :mail , tel= :tel , dateachat= :dateachat  where idfournisseurs= :idfournisseurs");
    query.bindValue(":idfournisseurs", idfournisseurs);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom",prenom);
    query.bindValue(":mail",mail);
    query.bindValue(":tel",tel);
    query.bindValue(":dateachat",dateachat);
            return    query.exec();

}
bool fournisseurs::SupprimerFournisseurs(int idfournisseurs)
{
    QSqlQuery query;

    query.prepare("Delete FROM fournisseurs WHERE idfournisseurs = :idfournisseurs");

    query.bindValue(":idfournisseurs",idfournisseurs);

    return query.exec();
}


