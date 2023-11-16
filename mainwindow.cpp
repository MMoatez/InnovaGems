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
#include <QPdfWriter>
#include "QPainter"
#include <QRegExpValidator>
#include <QTextStream>
#include <QFile>
#include <QDataStream>
#include <QIntValidator>
#include <QPdfWriter>
#include <QUrlQuery>
#include<QPieSlice >
#include<QPieSeries>
#include <QFileDialog>
#include<QtCharts>
#include "qrcode.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    client C;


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
   ui->tab_client_3->setModel(c.afficher());


   // @
    QRegExp emailRegExp("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,4}$");
    QValidator *emailValidator = new QRegExpValidator(emailRegExp, this);
    ui->le_adresse_mail->setValidator(emailValidator);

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

    QString num_tel=ui->le_num_tel->text();
   // QString date_inscrit=ui->date_inscrit->text();
    QString date_inscrit;


    QString adresse_mail = ui->le_adresse_mail->text();
     client c(CIN,nom,prenom,adresse,adresse_mail,num_tel,date_inscrit);

     bool test=c.ajouter();
       if (adresse_mail.contains('@'))
       {


         if(test )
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
       else
       {
           QMessageBox::warning(this, "Erreur", "L'adresse email doit contenir '@'");
           ui->le_adresse_mail->clear();
           ui->le_adresse_mail->setFocus();

       }


                       ui->le_cin->clear();
                       ui->le_nom->clear();
                       ui->le_prenom->clear();
                       ui->le_adresse->clear();
                       ui->le_num_tel->clear();
                       ui->le_adresse_mail->clear();





}



void MainWindow::on_pb_supprimer_clicked()
{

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



    ui->le_id_supp->clear();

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

    ui->le_cin->clear();
    ui->le_nom->clear();
    ui->le_prenom->clear();
    ui->le_adresse->clear();
    ui->le_num_tel->clear();
    ui->le_adresse_mail->clear();

  }

/*   button tri nahitha
void MainWindow::on_pushButton_clicked()
{ client c;
    QMessageBox msgBox;

 ui->tab_client_3->setModel(c.tri());
 QMessageBox::information(nullptr, QObject::tr("database is open"),
                     QObject::tr("tri successfully.\n"
                                 "Click Cancel to exit."), QMessageBox::Cancel);
}
*/
void MainWindow::on_PDF_clicked()
{
    QPdfWriter pdf("D:/Esprit/2em année/Projet/Client.pdf");

         QPainter painter(&pdf);
         QString strStream;

           QTextStream out(&strStream);
         int i = 4000;
                painter.setPen(Qt::blue);
                painter.setFont(QFont("Time New Roman", 25));
                painter.drawText(3000,1400,"Liste Des CLIENT");

                painter.setPen(Qt::black);
                painter.setFont(QFont("Time New Roman", 7));

                painter.drawRect(100,100,9400,2500);
                painter.drawRect(100,3000,9400,500);

            //    painter.drawPixmap(QRect(100,400,2000,2000),
             //   QPixmap("D:/Esprit/2em année/Projet/logo.png"));
              //  painter.setFont(QFont("Time New Roman", 9));


                painter.drawText(300,3300,"cin");
                painter.drawText(1300,3300,"nom");
                painter.drawText(2300,3300,"prenom");
                painter.drawText(3300,3300,"adresse ");
                painter.drawText(4300,3300,"adresse_email");
                painter.drawText(6500,3300,"numero telephone");
                painter.drawText(8000,3300,"date inscription ");


                painter.drawRect(100,3000,9400,9000);


                QSqlQuery query;
                query.prepare("select * from CLIENT");
                query.exec();
                while (query.next())
                {
                    painter.drawText(300,i,query.value(0).toString());
                    painter.drawText(1300,i,query.value(1).toString());
                    painter.drawText(2300,i,query.value(2).toString());
                    painter.drawText(3300,i,query.value(3).toString());
                    painter.drawText(4300,i,query.value(4).toString());
                    painter.drawText(6500,i,query.value(5).toString());
                    painter.drawText(8000,i,query.value(6).toString());



                   i = i + 350;
                }
                QMessageBox::information(this, QObject::tr("PDF Enregistré!"),
                QObject::tr("PDF Enregistré!.\n" "Click Cancel to exit."), QMessageBox::Cancel);
}

void MainWindow::on_tab_client_3_clicked(const QModelIndex &index)
{
    ui->le_cin->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),0)).toString());
    ui->le_nom->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),1)).toString());
    ui->le_prenom->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),2)).toString());
    ui->le_adresse->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),3)).toString());
    ui->le_adresse_mail->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),4)).toString());
    ui->le_num_tel->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),5)).toString());

}

void MainWindow::on_recherche_clicked()
{

    QString cin=ui->le_id_supp->text();
        QSqlQueryModel *verif=c.recherche(cin);
        if(c.rech(cin))
        {
        if (verif!=nullptr)
                     {
                         ui->tab_client_2->setModel((verif));
                         QMessageBox::information(this, QObject::tr("recherche successfully!"),
                         QObject::tr("recherche successfully!.\n" "Click Cancel to exit."), QMessageBox::Cancel);

        }
                     else
{
                         QMessageBox::information(this, QObject::tr("recherche failed!"),
                         QObject::tr("recherche failed!.\n" "Click Cancel to exit."), QMessageBox::Cancel);
}}
        else{ QMessageBox::critical(nullptr, QObject::tr("Not found"),
                                    QObject::tr("Not found \n"
                                                "Click Cancel to exit."), QMessageBox::Cancel);

        }

        ui->le_id_supp->clear();

}

void MainWindow::on_qrcode_clicked()
{

    QString text ="Client details :"+ ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),0)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),1)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),2)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),3)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),4)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),5)).toString()
                            +" "+ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(ui->tab_client_3->currentIndex().row(),6)).toString();
                    //text="user data";
                    using namespace qrcodegen;
                      // Create the QR Code object
                      QrCode qr = QrCode::encodeText( text.toUtf8().data(), QrCode::Ecc::MEDIUM );
                      qint32 sz = qr.getSize();
                      QImage im(sz,sz, QImage::Format_RGB32);
                        QRgb black = qRgb(  0,  0,  0);
                        QRgb white = qRgb(255,255,255);
                      for (int y = 0; y < sz; y++)
                        for (int x = 0; x < sz; x++)
                          im.setPixel(x,y,qr.getModule(x, y) ? black : white );
                      ui->qr_code->setPixmap( QPixmap::fromImage(im.scaled(256,256,Qt::KeepAspectRatio,Qt::FastTransformation),Qt::MonoOnly) );

}




void MainWindow::on_stat_clicked()
{



    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from CLIENT where CIN > 60000000 ");
    float id = model->rowCount();
    model->setQuery("select * from CLIENT where CIN between 40000000 and 60000000 ");
    float idd = model->rowCount();
    model->setQuery("select * from CLIENT where CIN <40000000 ");
    float iddd = model->rowCount();
    float total = id + idd + iddd;

    QString a = QString("moins de 50M " + QString::number((id * 100) / total, 'f', 2) + "%");
    QString b = QString("entre 10M et 50M " + QString::number((idd * 100) / total, 'f', 2) + "%");
    QString c = QString("+50M " + QString::number((iddd * 100) / total, 'f', 2) + "%");

    // Create the pie chart series
    QPieSeries *series = new QPieSeries();

    // Append data and set custom colors for each slice
    QPieSlice *slice1 = series->append(a, id);
    slice1->setBrush(QColor("#3498db"));  // Set color for the first slice

    QPieSlice *slice2 = series->append(b, idd);
    slice2->setBrush(QColor("#2ecc71"));  // Set color for the second slice

    QPieSlice *slice3 = series->append(c, iddd);
    slice3->setBrush(QColor("#e74c3c"));  // Set color for the third slice

    // Set label visibility and appearance for the first slice
    if (id != 0) {
        slice1->setLabelVisible();
        slice1->setPen(QPen());
    }

    if (idd != 0) {
        // Add label, explode and define brush for 2nd slice
        QPieSlice *slice2 = series->slices().at(1);
        //slice2->setExploded();
        slice2->setLabelVisible();
    }

    if (iddd != 0) {
        // Add labels to rest of slices
        QPieSlice *slice3 = series->slices().at(2);
        //slice3->setExploded();
        slice3->setLabelVisible();
    }

    // Create the chart widget
    QChart *chart = new QChart();

    // Add the series to the chart
    chart->addSeries(series);

    // Set the chart title and hide the legend
    chart->setTitle("Pourcentage Par CIN :Nombre Des Client " + QString::number(total));
    chart->legend()->hide();

    // Create the chart view
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->resize(1000, 500);
    chartView->show();


}




void MainWindow::on_comboBox_activated()
{
    if(ui->comboBox->currentText()=="Tri par CIN")
    {
        ui->tab_client_3->setModel(c.tri());
    }
    else if(ui->comboBox->currentText()=="Tri par Nom")
    {
        ui->tab_client_3->setModel(c.trierClientParNom());

    }
    else if(ui->comboBox->currentText()=="Tri par Adresse")
    {
        ui->tab_client_3->setModel(c.trierClientParAdresse());
    }

}

void MainWindow::on_pushButton_3_clicked()
{
    client f;
        QString CIN = ui->chercher_->text();

        if (!CIN.isEmpty())
        {
            // Perform the search and get the result
            QString foundcin = f.cherche(CIN);
            QString DATE_INSCRIT;

            if (!foundcin.isEmpty())
            {
                // Fetch the expiration date for the found medication
                QSqlQuery *query = new QSqlQuery;
            //    query->prepare("select DATE_INSCRIT from CLIENT where CIN like '%" + foundcin + "%';");
                  query->prepare("select DATE_INSCRIT from CLIENT where  CIN=:foundcin ");
                  query->bindValue(":foundcin", foundcin);


                query->exec();

                if (query->next()) {
                   DATE_INSCRIT = query->value("DATE_INSCRIT").toString();
                }

                // Check if the medication is expired
                if  (f.fidele(DATE_INSCRIT))   // (f.fidele(DATE_INSCRIT)==false)
                {
                    QMessageBox::information(this, "vous n'avez pas cher", "cher client " + foundcin + " ,vous n'avez pas depasse les 5 jours vous ne recevrez RIEN " );


                }
                else if(f.fidele(DATE_INSCRIT)==false)
                {
     QMessageBox::information(this, "bravo", "ce client " + foundcin + " eu 20 pourcent de remise ");

                }
            }
            else
            {
                QMessageBox::warning(this, "Aucun client trouvé", "Aucun client trouvé avec le cin: " + foundcin);
            }
        }
}
