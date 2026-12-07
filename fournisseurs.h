#ifndef FOURNISSEURS_H
#define FOURNISSEURS_H
#include <QString>
#include <QSqlQueryModel>
#include <QSqlQuery>
class fournisseurs
{
private:
    int idfournisseurs;
    QString nom;
    QString prenom;
    QString mail;
    int tel;
    QString dateachat;
    QString sexe;

public:
    fournisseurs();
    fournisseurs(int,QString,QString,QString,int,QString,QString);
    bool ajouterFournisseurs();
    QSqlQueryModel* AfficherFournisseurs();
    bool ModifierFournisseurs(int idfournisseurs,QString nom,QString prenom,QString mail,int tel,QString dateachat);
    bool SupprimerFournisseurs(int idfournisseurs);
    ///////////////////
    QSqlQueryModel* trieparnom();
    QSqlQueryModel* trieparprenom();
    QSqlQueryModel* trieparid();
};


#endif // FOURNISSEURS_H
