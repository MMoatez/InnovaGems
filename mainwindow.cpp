#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "client.h"
#include <QString>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlQueryModel>
#include <QObject>
#include "connection.h"
#include <QMessageBox>


#include <QIntValidator>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    client C;

    //ui->le_cin->setValidator(QValidator *validator = new QIntValidator(100, 999999999, this));
    QIntValidator *validator = new QIntValidator(100, 99999999, this);
    ui->le_cin->setValidator(validator);
    ui->le_id_supp->setValidator(validator);
    ui->le_num_tel->setValidator(validator);


    ui->le_nom->setInputMask("aaaaaaaaaaaaaaaaaaa");
    ui->le_prenom->setInputMask("aaaaaaaaaaaaaaaaaaa");
  //  ui->le_adresse->setInputMask("aaaaaaaaaaaaaaaaaaa");
  //  ui->le_adresse_mail->setInputMask("aaaaaaaaaaaaaaaaaaa");

    //tab
    ui->tab_client->setModel(c.afficher());


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_ajouter_clicked()
{
    QString CIN=ui->le_cin->text() ;
    QString nom=ui->le_nom->text();
    QString prenom=ui->le_prenom->text();
    QString adresse=ui->le_adresse->text();
    QString adresse_mail=ui->le_adresse_mail->text();
    QString num_tel=ui->le_num_tel->text();
   // QString date_inscrit=ui->date_inscrit->text();
    QString date_inscrit;

  /*  QTime Time  =QTime::currentTime() ;
    date_inscrit = Time.toString("H:m:s a") ;*/

    client c(CIN,nom,prenom,adresse,adresse_mail,num_tel,date_inscrit);


    bool test=c.ajouter();

         if(test)
       {           ui->tab_client_3->setModel(c.afficher());



           QMessageBox::information(nullptr, QObject::tr("database is open"),
                           QObject::tr("ajout successfully.\n"
                                       "Click Cancel to exit."), QMessageBox::Cancel);
                            ui->tab_client->setModel(c.afficher());
         }


           else
              { QMessageBox::critical(nullptr, QObject::tr("database is not open"),
                           QObject::tr("ajout failed.\n"
                                       "Click Cancel to exit."), QMessageBox::Cancel);}







}

void MainWindow::on_pb_supprimer_clicked()
{
  //  test=c.supprimer(c.getcin());
//CIN=ui->le_id_supp->text().toInt();
    QString cin=ui->le_id_supp->text();
        QMessageBox msgBox;
ui->tab_client_2->setModel(c.afficher());
    if(c.rech(cin))
       {
            if(c.supprimer(cin))
              {        ui->tab_client_2->setModel(c.afficher());

            msgBox.setText("Suppression avec succes.");
            ui->tab_client->setModel(c.afficher());
                  }
             else
            {
            msgBox.setText("Echec de suppression");

                 msgBox.exec();
                }}
    else
            { QMessageBox::critical(nullptr, QObject::tr("Not found"),
                                 QObject::tr("Not found \n"
                                             "Click Cancel to exit."), QMessageBox::Cancel);}





  }





void MainWindow::on_pb_modifier_clicked()
{
    QString CIN=ui->le_cin->text() ;
    QString nom=ui->le_nom->text();
    QString prenom=ui->le_prenom->text();
    QString adresse=ui->le_adresse->text();
    QString adresse_mail=ui->le_adresse_mail->text();
    QString num_tel=ui->le_num_tel->text();
   // QString date_inscrit=ui->date_inscrit->text();
    QString date_inscrit;

  /*  QTime Time  =QTime::currentTime() ;
    date_inscrit = Time.toString("H:m:s a") ;*/

    client c(CIN,nom,prenom,adresse,adresse_mail,num_tel,date_inscrit);

    QMessageBox QMessageBox ;
    if(c.rech(CIN))
      {
      if (c.modifer(CIN,nom,prenom,adresse,adresse_mail,num_tel))
      {
          ui->tab_client_3->setModel(c.afficher());

          QMessageBox::information(nullptr, QObject::tr("database is open"),
                          QObject::tr("UPDATE successfully.\n"
                                      "Click Cancel to exit."), QMessageBox::Cancel);}


          else
             { QMessageBox::critical(nullptr, QObject::tr("database is not open"),
                          QObject::tr("UPDATE failed \n"
                                      "Click Cancel to exit."), QMessageBox::Cancel);
      }}

      else{ QMessageBox::critical(nullptr, QObject::tr("Not found"),
                                  QObject::tr("Not found \n"
                                              "Click Cancel to exit."), QMessageBox::Cancel);

      }
  }

