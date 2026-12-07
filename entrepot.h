#ifndef ENTREPOT_H
#define ENTREPOT_H
#include <QString>
#include <QSqlQueryModel>
#include <QStandardItemModel>
#include <QProgressBar>
#include <QtCharts>

class Entrepot
{
private:
    int ID_ARTICLE;
    QString nomArticle;
    int QuantiteArticle;
    QString DateEnrg;

public:

    Entrepot();
    Entrepot(int,QString,int,QString);
    bool ajouterEntrepot();
    QSqlQueryModel* AfficherEntrepot();
    QSqlQueryModel * afficheroncomboDEnt();
    bool ModifierEntrepot(int idEntrepot,QString nomArticle, int QuantiteArticle,QString DateEnrg);
    bool SupprimerEntrepot(int);
    QSqlQueryModel * NombreLignesEntrepot();


    void saveHistorique(const QString &action);
    QStandardItemModel* lireHistoriqueEtRetournerModele();
    void updateProgressBar(QProgressBar *progressBar);
    QChartView* performStatisticalAnalysis(const QString& criteria);
    void genererPDF();
    QSqlQueryModel * trier(const QString &critere,const QString &order);
    QSqlQueryModel* rechercher(const QString &recherche, const QString &critere);


};


#endif // ENTREPOT_H
