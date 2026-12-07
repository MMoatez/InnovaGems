#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "client.h"
#include "atelier.h"
#include "smtp.h"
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
#include "incendie.h"
#include <arduino.h>

#include <QInputDialog>
#include <QValidator>
#include <QDebug>
#include <QSerialPort>
#include <QSqlQuery>
#include <QSqlError>


#include <QPrinter>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QGraphicsView>
#include <QIntValidator>
#include <QPdfWriter>
#include <QUrlQuery>
#include "QPainter"
#include <QtCharts>
#include <QChartView>
#include <QVBoxLayout>
#include <QtCharts>
#include<QPieSeries>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>


#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>
#include<QFrame>



using namespace std;
#include"employe.h"
#include"connection.h"
#include <iostream>
#include<QDate>
#include <QTextDocument>
#include "password.h"
#include "ui_password.h"
#include <QSqlRecord>
#include "verification.h"
#include "ui_verification.h"
#define file_tx "^[A-Za-z ]+$" // For text fields
#define file_ex "^[0-9]+$" // For numeric fields
#define file_num "^[0-9]{1,8}$" // For numeric fields with a maximum of 8  digits
#define file_mail  "^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,4}$"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableViewfourn->setModel(fourn.AfficherFournisseurs());
    QIntValidator *validator2 = new QIntValidator(0, 999999, this);
    QRegExp regex("[A-Za-z]+");
    QRegExpValidator *validatorstr2 = new QRegExpValidator(regex, this);
    ui->LineEditidFournisseur->setValidator(validator2);
    ui->LineEditidFournisseur_2->setValidator(validator2);
    ui->LineEditidFournisseur_5->setValidator(validator2);

    ui->lineEditnom->setValidator(validatorstr2);
    ui->lineEditnom_2->setValidator(validatorstr2);
    ui->lineEditprenom->setValidator(validatorstr2);
    ui->lineEditprenom_2->setValidator(validatorstr2);
    ui->lineEdittel->setValidator(validator2);

     populatePieChart();
    client C;
    arduino A;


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
    //--------------------------------------------------------------Walide-------------------------
    ui->tableViewEntrepot->setModel(Ent.AfficherEntrepot());
    ui->comboBoxSup->setModel(Ent.afficheroncomboDEnt());
    ui->tableViewEntrepot_2->setModel(Ent.NombreLignesEntrepot());
    QDate dateActuelle = QDate::currentDate();
    ui->DateEnrg->setDate(dateActuelle);
    QIntValidator *validatorWal = new QIntValidator(0, 999999, this);
    ui->IdArticle->setValidator(validatorWal);

    ui->tableViewEntrepot_3->setModel(Ent.lireHistoriqueEtRetournerModele());
 //   QProgressBar *progressBar = new QProgressBar(this);
    progressBar->setGeometry(QRect(1000, 600, 200, 50));
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(ui->centralWidget->layout());
    if (!layout) {
        layout = new QVBoxLayout(ui->centralWidget);
        ui->centralWidget->setLayout(layout);
    }
   // layout->addWidget(ui->tabWidget_3);
    layout->addWidget(progressBar);
layout->setAlignment(progressBar, Qt::AlignBottom);
Ent.updateProgressBar(progressBar);
//ui->centralWidget->update();

    Ent.updateProgressBar(progressBar);


    connect(ui->comboBox, SIGNAL(currentIndexChanged(QString)), this, SLOT(on_comboBox_currentIndexChanged(QString)));
    connect(ui->ordre, SIGNAL(currentIndexChanged(QString)), this, SLOT(on_ordre_currentIndexChanged(QString)));
    connect(ui->RechLineEdit, SIGNAL(textChanged(QString)), this, SLOT(updateSearch()));
    connect(ui->comboRech, SIGNAL(currentIndexChanged(int)), this, SLOT(updateSearch()));
   /* int ret = A.connect_arduino();
      switch(ret){
          case 0:
              qDebug() << "Arduino est disponible et connecté à :" << A.getarduino_port_name();
              connect(A.getserial(), SIGNAL(readyRead()), this, SLOT(checkCodeFromArduino()));
              break;
          case 1:
              qDebug() << "Arduino est disponible mais pas connecté à :" << A.getarduino_port_name();
              break;
          case -1:
              qDebug() << "Arduino n'est pas disponible";
      }*/
   // QObject::connect(A.getserial(),SIGNAL(readyRead()),this,SLOT(alert()));

//Ahlem
      ui->stackedWidget->setCurrentIndex(0);

      ui->tableViewEMP->setModel(EM.afficher());
      // Connect the sorting button click signal to the sorting slot
          connect(ui->pushButton_trierParNom, SIGNAL(clicked()), this, SLOT(on_pushButton_trierParNom_clicked()));
          connect(ui->pushButton_rechercherParID, SIGNAL(clicked()), this, SLOT(on_pushButton_rechercherParID_clicked()));
          connect(ui->on_pdf_clicked, SIGNAL(clicked()), this, SLOT(on_pdf_clicked()));

          ui->lineEdit_ID_2->setValidator(new QRegExpValidator(QRegExp(file_ex), this));
          ui->lineEdit_NOM_2->setValidator(new QRegExpValidator(QRegExp(file_tx), this));
          ui->lineEdit_PRENOM_2->setValidator(new QRegExpValidator(QRegExp(file_tx), this));
           ui->lineEdit_TELEPHONE_2->setValidator(new QRegExpValidator(QRegExp(file_ex), this));

           ui->lineEdit_ROLE_2->setValidator(new QRegExpValidator(QRegExp(file_tx), this));

          ui->lineEdit_TELEPHONE->setValidator(new QRegExpValidator(QRegExp(file_num), this));



   // Create a regular expression pattern for email validation
   QString emailPattern = "^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,4}$";
   QRegExp emailRegExpp(emailPattern, Qt::CaseInsensitive);

   // Create and set the email validator
   QRegExpValidator* emailValidatorr = new QRegExpValidator(emailRegExpp, this);
   ui->lineEdit_MAIL->setValidator(emailValidatorr);
   ui->lineEdit_MAIL_2->setValidator(emailValidator);


   ui->lineEdit_ID->setValidator(new QRegExpValidator(QRegExp(file_ex), this));
   ui->lineEdit_NOM->setValidator(new QRegExpValidator(QRegExp(file_tx), this));
   ui->lineEdit_PRENOM->setValidator(new QRegExpValidator(QRegExp(file_tx), this));
    ui->lineEdit_TELEPHONE->setValidator(new QRegExpValidator(QRegExp(file_ex), this));

    ui->lineEdit_ROLE->setValidator(new QRegExpValidator(QRegExp(file_tx), this));

   ui->lineEdit_TELEPHONE->setValidator(new QRegExpValidator(QRegExp(file_num), this));

}
void MainWindow::update_label()
{
    data = "";
       data = A.read_from_arduino();

       qDebug() << data;
       if (data != "")
       {
           // Find the index of the ',' delimiter
           int commaIndex = data.indexOf(',');

           if (commaIndex != -1) {
               // Extract id and quantity using substring
               QString idStr = data.left(commaIndex);
               QString quantity = data.mid(commaIndex + 1);

               // Convert id to int
               int id = idStr.toInt();

               // Call the modifierquantite function
               QString result = A.modifierQuantite(id, quantity);

               // If the result is not "0", extract name and new quantity using substring
               if (result != "0") {
                      qDebug() << "result"<<result;
                      QByteArray x=result.toUtf8();
                      qDebug() << x ;
                      A.write_to_arduino(x);

               }else {

                   A.write_to_arduino("0");
               }
           }
       }
       ui->tableViewEMP->setModel(EM.afficher());
}
MainWindow::~MainWindow()
{
    delete ui;
    A.close_arduino();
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

    QString age=ui->le_age->text() ;


    QString adresse_mail = ui->le_adresse_mail->text();
     client c(CIN,nom,prenom,adresse,adresse_mail,num_tel,date_inscrit,age);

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
                       ui->le_age->clear();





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

    QString age=ui->le_age->text();


    client c(CIN,nom,prenom,adresse,adresse_mail,num_tel,date_inscrit,age);

    QMessageBox QMessageBox ;
    if(c.rech(CIN))
      {
      if (c.modifer(CIN,nom,prenom,adresse,adresse_mail,num_tel,age))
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
    ui->le_age->clear();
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
    QPdfWriter pdf("D:/Esprit/2em année/Projet/cyrine/Client.pdf");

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


                painter.drawText(200,3300,"cin");
                painter.drawText(1000,3300,"nom");
                painter.drawText(1750,3300,"prenom");
                painter.drawText(2600,3300,"age");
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
                    painter.drawText(200,i,query.value(0).toString());
                    painter.drawText(1000,i,query.value(1).toString());
                    painter.drawText(1750,i,query.value(2).toString());
                    painter.drawText(2600,i,query.value(8).toString());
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

    ui->le_age->setText(ui->tab_client_3->model()->data(ui->tab_client_3->model()->index(index.row(),8)).toString());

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
    model->setQuery("select * from CLIENT where age > 0 ");
    float id = model->rowCount();
    model->setQuery("select * from CLIENT where age between 40 and 60 ");
    float idd = model->rowCount();
    model->setQuery("select * from CLIENT where age > 60 ");
    float iddd = model->rowCount();
    float total = id + idd + iddd;

    QString a = QString("moins de 40ans " + QString::number((id * 100) / total, 'f', 2) + "%");
    QString b = QString("entre 40ans et 60ans " + QString::number((idd * 100) / total, 'f', 2) + "%");
    QString c = QString("+60ans " + QString::number((iddd * 100) / total, 'f', 2) + "%");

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
    chart->setTitle("Pourcentage Par AGE  " );    // :Nombre Des Client      + QString::number(total)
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
                if  (f.fidele(DATE_INSCRIT)==false)   // (f.fidele(DATE_INSCRIT)==false)
                {
                    QMessageBox::information(this, "vous n'avez pas cher", "cher client " + foundcin + " ,vous n'avez pas depasse les 5 jours vous ne recevrez RIEN " );


                }
                else if(f.fidele(DATE_INSCRIT))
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




void MainWindow::on_le_id_supp_textEdited(const QString &text)
{
    QString searchText = text;
    QSqlQueryModel *model = new QSqlQueryModel;
    QSqlQuery query;

    // Search in the "CIN" column of the "CLIENT" table
    query.prepare("SELECT * FROM CLIENT WHERE CIN LIKE :CIN");
    query.bindValue(":CIN", "%" + searchText + "%");


    if (query.exec()) {
        model->setQuery(query);
        ui->tab_client_2->setModel(model);
    } else {
        qDebug() << "Query error:" << query.lastError().text();
    }
}






void MainWindow::on_arduino_clicked()
{
    incendie inc;
    //inc=new incendie(this);
    inc.exec();
}
//tebaa walide eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee
bool MainWindow::updateCodeInDatabase(const QString& oldCode, const QString& newCode) {
    QSqlQuery query;

    query.prepare("UPDATE pass SET code = :newCode WHERE code = :oldCode");

    query.bindValue(":newCode", newCode);
    query.bindValue(":oldCode", oldCode);


    if (query.numRowsAffected() <= 0) {
        qDebug() << "Aucune ligne mise à jour. Le code ancien n'existe peut-être pas.";
        return false;
    }

    return true;
}

void MainWindow::checkCodeFromArduino() {
    if (A.getserial()->canReadLine()) {
        QByteArray data = A.getserial()->readLine();
        QString code = QString::fromStdString(data.toStdString()).trimmed();
        qDebug() << "Données reçues de l'Arduino :" << code;

        if (verifyCodeInDatabase(code)) {
            A.write_to_arduino("VALID\n"); // Code valide
        } else {
            A.write_to_arduino("INVALID\n"); // Code non valide
        }
    }
}
bool MainWindow::verifyCodeInDatabase(const QString& code) {
    QSqlQuery query;
    query.prepare("SELECT name FROM pass WHERE code = :code"); // Adjust the SQL query to also retrieve the user's name
    query.bindValue(":code", code);
    qDebug() << "Verif code :" << code;

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'exécution de la requête : " << query.lastError();
        return false;
    }

    if (query.next()) {
        QString name = query.value(0).toString(); // Retrieve the user's name
        if (!name.isEmpty()) {
            QMessageBox::information(nullptr, QObject::tr("OK"),
                                     QObject::tr("Code valide, bienvenue ") + name, // Display the name in the message box
                                     QMessageBox::Ok);
            A.write_to_arduino("VALID:" + name.toUtf8() + "\n"); // Send the valid signal and the name to the Arduino
            return true; // The code exists in the database
        }
    }
    QMessageBox::information(nullptr, QObject::tr("OK"),
                             QObject::tr("Code non valide"),
                             QMessageBox::Ok);
    A.write_to_arduino("INVALID\n");
    return false; // The code does not exist
}
void MainWindow::on_pushButtonAjouterEntrepot_clicked()
{
    Entrepot Ent(ui->IdArticle->text().toInt(),ui->nomArticle->text(),ui->spinBoxQte->text().toInt(),ui->DateEnrg->text());
       bool test= Ent.ajouterEntrepot();
       ui->tableViewEntrepot->setModel(Ent.AfficherEntrepot());

       ui->comboBoxSup->setModel(Ent.afficheroncomboDEnt());
       ui->tableViewEntrepot_2->setModel(Ent.NombreLignesEntrepot());
       ui->tableViewEntrepot_3->setModel(Ent.lireHistoriqueEtRetournerModele());
        Ent.updateProgressBar(progressBar);
}

void MainWindow::on_tableViewEntrepot_clicked(const QModelIndex &index)
{
    if (index.isValid()) {
        int row = index.row();
        int idArticle = ui->tableViewEntrepot->model()->index(row, 0).data().toInt();
        QString nomArticle = ui->tableViewEntrepot->model()->index(row, 1).data().toString();
        int quantiteArticle = ui->tableViewEntrepot->model()->index(row, 2).data().toInt();
        QString dateEnrg = ui->tableViewEntrepot->model()->index(row, 3).data().toString();
        QDate date = QDate::fromString(dateEnrg, "dd/MM/yyyy");



        ui->IdArticle->setText(QString::number(idArticle));
        ui->nomArticle->setText(nomArticle);
        ui->spinBoxQte->setValue(quantiteArticle);
        ui->DateEnrg->setDate(date); // Utiliser la date convertie
    }
}

void MainWindow::on_pushButtonModif_clicked()
{
    bool    test=Ent.ModifierEntrepot(ui->IdArticle->text().toInt(),ui->nomArticle->text(),ui->spinBoxQte->text().toInt(),ui->DateEnrg->text()) ;
          if (test)
          {    ui->comboBoxSup->setModel(Ent.afficheroncomboDEnt());
              ui->tableViewEntrepot_2->setModel(Ent.NombreLignesEntrepot());
              ui->tableViewEntrepot_3->setModel(Ent.lireHistoriqueEtRetournerModele());
              Ent.updateProgressBar(progressBar);


                  ui->tableViewEntrepot->setModel(Ent.AfficherEntrepot());
              QMessageBox::information(nullptr,QObject::tr("OK"),
                                   QObject::tr("modification établie"),
                                   QMessageBox::Ok);}
          else{
          QMessageBox::critical(nullptr,QObject::tr("ERROR404"),
                                  QObject::tr("modification non établie"),
                                  QMessageBox::Cancel);}
}

void MainWindow::on_pushButtonSupprimer_clicked()
{
    bool test=Ent.SupprimerEntrepot(ui->comboBoxSup->currentText().toInt());
    if(test)
    {ui->tableViewEntrepot->setModel(Ent.AfficherEntrepot());//actualisation taa afficher
        ui->comboBoxSup->setModel(Ent.afficheroncomboDEnt());
        ui->tableViewEntrepot_2->setModel(Ent.NombreLignesEntrepot());
        ui->tableViewEntrepot_3->setModel(Ent.lireHistoriqueEtRetournerModele());
        Ent.updateProgressBar(progressBar);


        QMessageBox::information(nullptr,QObject::tr("ok"),
                                     QObject::tr("suppression succful .\n"),
                    QMessageBox::Cancel);
        }

        else
            QMessageBox::critical(nullptr,QObject::tr("supprimer not open"),
                                    QObject::tr("click cancel to exist"),
                                    QMessageBox::Cancel);
}

void MainWindow::on_stat_2_clicked()
{
    chartView = Ent.performStatisticalAnalysis("QuantiteArticle");

    chartView->setParent(ui->chartWidget);

        // Set the layout for the chartWidget to center the chartView
        QVBoxLayout *layout = new QVBoxLayout; // QVBoxLayout will respect the aspect ratio
        layout->addWidget(chartView);
        layout->setAlignment(chartView, Qt::AlignCenter); // Center the chartView
        ui->chartWidget->setLayout(layout); // Apply the layout to your chart widget

        chartView->setFixedSize(800, 600); // Set your desired width and height
        chartView->show();
}

void MainWindow::on_pushButtonPDF_clicked()
{
    Ent.genererPDF();
}

void MainWindow::on_triertab_clicked()
{ QString critere = ui->comboBox_2->currentText();
    QString ordre = ui->ordre->currentText() ;
   // QSqlQueryModel* sortedModel = ;
    ui->tableViewEntrepot->setModel(Ent.trier(critere, ordre));

}
QSqlQueryModel* Entrepot::rechercher(const QString &recherche, const QString &critere)
{
    QSqlQueryModel *model = new QSqlQueryModel();

    // Construct the SQL query with a WHERE clause that uses LIKE for partial matching
    QString queryString = QString("SELECT * FROM ARTICLE WHERE %1 LIKE '%%2%'")
                          .arg(critere).arg(recherche);

    model->setQuery(queryString);



    return model;
}
void MainWindow::updateSearch()
{
    QString searchText = ui->RechLineEdit->text();
    QString searchCriteria = ui->comboRech->currentText();

    QSqlQueryModel* searchModel = Ent.rechercher(searchText, searchCriteria);
    ui->tableViewEntrepot->setModel(searchModel);
}

void MainWindow::on_pushButton_ajouter_clicked()
{
    int ID = ui->lineEdit_ID_2->text().toInt();
   QString NOM = ui->lineEdit_NOM_2->text();
   QString PRENOM= ui->lineEdit_PRENOM_2->text();
   QString ADRESSE = ui->LineEdit_ADR_2->text();
   QString MAIL=ui->lineEdit_MAIL_2->text();
   int TELEPHONE=ui->lineEdit_TELEPHONE_2->text().toInt();
    QString LOGIN=ui->lineEdit_LOGIN_2->text();
     QString PASSWORD=ui->lineEdit_PASSWORD_2->text();
QString QUESTION=ui->lineEdit_QUESTION_2->text();
QString REPONSE=ui->lineEdit_REPONSE_2->text();
 QString ROLE=ui->lineEdit_ROLE_2->text();

Employe EM(ID,NOM,PRENOM,ADRESSE,MAIL,LOGIN,PASSWORD,QUESTION,REPONSE,ROLE,TELEPHONE);
bool test=EM.ajouter();
if (test){
   ui->tableViewEMP->setModel(EM.afficher());
   QMessageBox::information(nullptr, QObject::tr("ok"),
               QObject::tr("ajout avec success.\n"
                           "Click Cancel to exit."), QMessageBox::Cancel);

ui->tableViewEMP->setModel(EM.afficher());
}
else{
   QMessageBox::critical(nullptr, QObject::tr("not ok"),
               QObject::tr(" ajout non effectué.\n"
                           "Click Cancel to exit."), QMessageBox::Cancel);

}
}

void MainWindow::on_pushButton_generateStatistics_clicked()
{
    QChartView *chartView = em.stat();
        chartView->show();
}

void MainWindow::on_pushButton_6_clicked()
{
    // Retrieve the values from the QLineEdit widgets
    QString username = ui->login_name->text();
    QString password = ui->login_mdp->text();

    // Call the getAccess function to check credentials
    int hasAccess =em.getAccess(username, password);
qDebug()<<hasAccess;
    if (hasAccess==1) {
        // If access is granted, switch to the next view in QStackedWidget
        int nextViewIndex =hasAccess; // Replace with the index of the next view in your QStackedWidget
        ui->stackedWidget->setCurrentIndex(nextViewIndex);
    } else {
        // If access is not granted, display an error message or take appropriate action
        QMessageBox::warning(this, "Access Denied", "Invalid username or login.");
    }
}

void MainWindow::on_on_pdf_clicked_clicked()
{
    QString strStream;
            QTextStream out(&strStream);


    QString fileName = QFileDialog::getSaveFileName((QWidget* )0, "Export PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty()) { fileName.append(".pdf"); }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPaperSize(QPrinter::A4);
    printer.setOutputFileName(fileName);
    const int rowCount = ui->tableViewEMP->model()->rowCount();
    const int columnCount = ui->tableViewEMP->model()->columnCount();
    QString TT = QDate::currentDate().toString("yyyy/MM/dd");
    out <<"<html>\n"
          "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
        << "<title>ERP - Liste des EMPLOYES <title>\n "
        << "</head>\n"
        "<body bgcolor=#ffffff link=#5000A0>\n"
        "<h1 style=\"text-align: center;\"><strong> Liste des EMPLOYES </strong></h1>"
        "<h5 style=\"text-align: center;\">Le : "+TT+"</h5>"
        "<br>\n"
        "<table style=\"text-align: center; font-size: 12;\" border=1>\n "
          "</br> </br>";
    // headers
    out << "<thead><tr bgcolor=#d6e5ff>";
    for (int column = 0; column < columnCount; column++)
        if (!ui->tableViewEMP->isColumnHidden(column))
            out << QString("<th>%1</th>").arg(ui->tableViewEMP->model()->headerData(column, Qt::Horizontal).toString());
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount; row++) {
        out << "<tr>";
        for (int column = 0; column < columnCount; column++) {
            if (!ui->tableViewEMP->isColumnHidden(column)) {
                QString data =ui->tableViewEMP->model()->data(ui->tableViewEMP->model()->index(row, column)).toString().simplified();
                out << QString("<td bkcolor=0>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }
    out <<  "</table>\n"
        "</body>\n"
        "</html>\n";

    QTextDocument doc;
    doc.setHtml(strStream);
    doc.print(&printer);
}

void MainWindow::on_tableViewEMP_clicked(const QModelIndex &index)
{

}

void MainWindow::on_pushButton_supp_clicked()
{
    QString IDString = ui->lineEdit_13->text();  // Get the text as a QString

    // Convert the QString to an int
    bool conversionOK;
    int ID = IDString.toInt(&conversionOK);

    if (conversionOK) {
        // The conversion to int was successful
        bool test =EM.supprimer(ID);
        if (test) {
            ui->tableViewEMP->setModel(EM.afficher());
            QMessageBox::information(nullptr, QObject::tr("ok"),
                QObject::tr("suppression avec succès.\nClick Cancel to exit."), QMessageBox::Cancel);
        } else
        {
            QMessageBox::critical(nullptr, QObject::tr("not ok"),
                QObject::tr("suppression non effectuée.\nClick Cancel to exit."), QMessageBox::Cancel);
        }
    } else {
        // Handle the case where the conversion to int failed
        QMessageBox::critical(nullptr, QObject::tr("Error"),
            QObject::tr("Invalid ID format. Please enter a valid integer."), QMessageBox::Cancel);
    }
}

void MainWindow::on_pushButton_trierParNom_clicked()
{
    Employe e;
      QSqlQueryModel* model = e.trierParNom();
         ui->tableViewEMP->setModel(model);
}

void MainWindow::on_lineEdit_13_textEdited(const QString &arg1)
{
    QString searchText = arg1;
    QSqlQueryModel *model = new QSqlQueryModel;
    QSqlQuery query;


    query.prepare("SELECT * FROM EMPLOYE WHERE ID LIKE :ID");
    query.bindValue(":ID", "%" + searchText + "%");


    if (query.exec()) {
        model->setQuery(query);
        ui->tableViewEMP->setModel(model);
    } else {
        qDebug() << "Query error:" << query.lastError().text();
    }
}

void MainWindow::on_pushButton_modifier_clicked()
{
    int ID = ui->lineEdit_ID->text().toInt();
    QString NOM = ui->lineEdit_NOM->text();
    QString PRENOM= ui->lineEdit_PRENOM->text();
    QString ADRESSE = ui->LineEdit_ADR->text();
    QString MAIL=ui->lineEdit_MAIL->text();
    int TELEPHONE=ui->lineEdit_TELEPHONE->text().toInt();
     QString LOGIN=ui->lineEdit_LOGIN->text();
      QString PASSWORD=ui->lineEdit_PASSWORD->text();
 QString QUESTION=ui->lineEdit_QUESTION->text();
 QString REPONSE=ui->lineEdit_REPONSE->text();
  QString ROLE=ui->lineEdit_ROLE->text();
    bool modification = EM.modifier(ID , NOM, PRENOM,ADRESSE, MAIL  ,LOGIN ,PASSWORD ,QUESTION  ,REPONSE ,ROLE ,TELEPHONE );
    if (modification)
    {
        QMessageBox::information(this, "Success", "Modification successful.");
        ui->tableViewEMP->setModel(EM.afficher()); // Refresh
    } else {
        QMessageBox::critical(this, "Error", "Modification failed.");
    }
}

void MainWindow::on_pushButton_7_clicked()
{
    QString enteredId;
    QString enteredResponse;
    password passwordDialog(this);

    if (passwordDialog.exec() == QDialog::Accepted) {
        enteredId = passwordDialog.getverify_id();
qDebug()<<"enteredId : "<<enteredId;
        // Verify the user
        if (em.employeeExists(enteredId)) {
            // Display verification dialog
            verification ver(this);
  QSqlQueryModel* userModel = em.rechercherParID(enteredId.toInt());
          if (userModel->rowCount() > 0) {
                    QString verifyQuestion = userModel->record(0).value("QUESTION").toString();
                ver.setverify_question(verifyQuestion);
          }



            if (ver.exec() == QDialog::Accepted) {
                // Retrieve the question and answer from the database based on the entered ID


                if (userModel->rowCount() > 0) {

                    QString verifyAnswer = userModel->record(0).value("REPONSE").toString();

                    // Set the question in the verification dialog


                    // Get the entered answer and verify
                    QString enteredAnswer = ver.getverify_reponse();

                    if (enteredAnswer == verifyAnswer) {


qDebug()<< userModel->record(0).value("LOGIN").toString();
      QMessageBox::warning(this, "User   Found", userModel->record(0).value("LOGIN").toString());

                    } else {
                        // Incorrect answer
                        QMessageBox::warning(this, "Incorrect Answer", "The entered answer is incorrect.");
                    }
                } else {
                    // Handle the case where the user with entered ID is not found
                    QMessageBox::warning(this, "User Not Found", "User with entered ID not found.");
                }

                // Clean up the memory allocated for the QSqlQueryModel
                delete userModel;
            }
        } else {
            // Handle the case where the user with entered ID does not exist
            QMessageBox::warning(this, "User Not Found", "User with entered ID not found.");
        }
    }
}

void MainWindow::on_pushButton_ajouter_2_clicked()
{
    // Recuperation des informations saisies dans les champs
    QString ID_EQUIPEMENT = ui->lineEdit_ID_EQUIPEMENT->text();
    QString NOM_EQUIPEMENT = ui->lineEdit_nom->text();
    QString ETAT = ui->lineEdit_etat->text();
    QString DISPONIBILITE = ui->lineEdit_disponibilite->text().toLower();

    if (DISPONIBILITE != "oui" && DISPONIBILITE != "non") {
        QMessageBox::warning(this, "Avertissement", "La disponibilité doit être 'oui' ou 'non'.");
        return;  // Arrêter le processus d'ajout si la vérification échoue
    }

    QString COUT = ui->lineEdit_cout->text();
    QDate DATE_DERNIERE_MAINTENANCE = ui->dateEdit->date();

    Atelier Ate(ID_EQUIPEMENT, NOM_EQUIPEMENT, ETAT, DISPONIBILITE, COUT, DATE_DERNIERE_MAINTENANCE);


    bool test = Ate.ajouter();

    if (test) {
         //afficherStatistiques();
        ui->tableView->setModel(Ate.afficher());
        QMessageBox::information(nullptr, QObject::tr("database is open"),
                                 QObject::tr("ajout successfully.\nClick Cancel to exit."), QMessageBox::Cancel);
        ui->tableView->setModel(Ate.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("database is not open"),
                              QObject::tr("ajout failed.\nClick Cancel to exit."), QMessageBox::Cancel);
    }
}

void MainWindow::on_pushButton_modifier_2_clicked()
{
    QString ID_EQUIPEMENT = ui->lineEdit_ID_EQUIPEMENT->text();
    QString NOM_EQUIPEMENT = ui->lineEdit_nom->text();
    QString ETAT = ui->lineEdit_etat->text();
    QString DISPONIBILITE = ui->lineEdit_disponibilite->text();
    QString COUT=ui->lineEdit_cout->text();
    QDate DATE_DERNIERE_MAINTENANCE = ui->dateEdit->date();



    bool modification = Ate.modifier(ID_EQUIPEMENT, NOM_EQUIPEMENT, ETAT, DISPONIBILITE, COUT, DATE_DERNIERE_MAINTENANCE);

    if (modification)
    {
        QMessageBox::information(this, "Success", "Modification successful.");
        ui->tableView->setModel(Ate.afficher()); // Refresh
    } else {
        QMessageBox::critical(this, "Error", "Modification failed.");
    }
}

void MainWindow::on_pushButton_triID_clicked()
{
    ui->tableView->setModel(Ate.trierParID());

}
void MainWindow::on_pushButton_triNom_clicked()
{
    ui->tableView->setModel(Ate.trierParNom());
}

void MainWindow::on_pushButton_triCout_clicked()
{
    ui->tableView->setModel(Ate.trierParCout());
}




void MainWindow::on_search_textChanged(const QString &arg1)
{
    QSqlQueryModel *model=new QSqlQueryModel;
    QSqlQuery query;


       query.prepare("SELECT * FROM atelierEQUIPEMENT WHERE NOM_EQUIPEMENT LIKE :NOM_EQUIPEMENT");
       query.bindValue(":NOM_EQUIPEMENT", "%" + arg1 + "%");


       if (query.exec()) {
           model->setQuery(query);
           ui->tableView->setModel(model);
       } else {
           qDebug() << "Query error:" << query.lastError().text();
       }
}

void MainWindow::on_pushButton_supprimer_clicked()
{
    QString ID_EQUIPEMENT = ui->lineEdit_IDS->text().trimmed();


    if (Ate.rechercher(ID_EQUIPEMENT)) {

        if (Ate.supprimer(ID_EQUIPEMENT)) {
            QMessageBox::information(this, "Success", "Deletion successful.");
            ui->tableView->setModel(Ate.afficher()); // Refresh
        } else {

            QMessageBox::critical(this, "Error", "Deletion failed.");
        }
    } else {

        QMessageBox::warning(this, "Warning", "ID_EQUIPEMENT not found.");
    }
}

void MainWindow::on_pushButton_genererPDF_clicked()
{
    QString detailsAtelier = Ate.PDFDetailsAtelier();

    if (!detailsAtelier.isEmpty()) {
        QPrinter printer;
        QString filename = QFileDialog::getSaveFileName(this, "Enregistrer le PDF", "", "PDF Files (*.pdf)");

        if (!filename.isEmpty()) {
            printer.setOutputFormat(QPrinter::PdfFormat);
            printer.setOutputFileName(filename);

            QTextDocument doc;
            QTextCursor cursor(&doc);
            cursor.insertText(detailsAtelier);

            doc.print(&printer);
            QMessageBox::information(this, "Succès", "Le rapport PDF a été généré avec succès.");
        }
    } else {
        QMessageBox::warning(this, "Avertissement", "Aucun détail d'atelier à générer en PDF.");
    }
}
void MainWindow::populatePieChart() {
/*    QPieSeries *series = new QPieSeries();

    QSqlQuery query;
    if (!query.exec("SELECT DISPONIBILITE, COUNT(*) FROM ATELIEREQUIPEMENT GROUP BY DISPONIBILITE")) {
        qDebug() << "Query error:" << query.lastError().text();
        return;
    }

    while (query.next()) {
        QString category = query.value(0).toString();
        int count = query.value(1).toInt();

        QPieSlice *slice = series->append(category, count);
        slice->setLabel(category + ": " + QString::number(count));
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Disponibilite des equipements");
    chart->setMinimumSize(600, 600);
    chart->setMaximumSize(700, 700);
    QChartView *chartView = new QChartView(chart, ui->chartView);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *chartLayout = new QVBoxLayout(ui->chartView);
    chartLayout->addWidget(chartView);
    chart->update();*/
}


void MainWindow::on_pushButton_reserver_clicked()
{
    Atelier atelier;
    QString ID_EQUIPEMENT = ui->lineEdit_ID_EQUIPEMENTS->text();
    QDate DATE_DEBUT_RESERVATION = ui->dateEdit_debut->date();
    QDate DATE_FIN_RESERVATION = ui->dateEdit_fin->date();
    QString EMAIL = ui->lineEdit_mail->text();

    atelier.setDATE_DEBUT_RESERVATION(DATE_DEBUT_RESERVATION);
    atelier.setDATE_FIN_RESERVATION(DATE_FIN_RESERVATION);
    atelier.setEMAIL(EMAIL);

    if (atelier.reserver(ID_EQUIPEMENT, DATE_DEBUT_RESERVATION, DATE_FIN_RESERVATION, EMAIL)) {
    // Réservation réussie
    QMessageBox::information(this, "Success", "Réservation effectuée avec succès.");
    //envoi du mail
    Smtp * smtp = new Smtp("liftapp420@gmail.com" , "ofil rboi dphq mvbr", "smtp.gmail.com",465);
    connect(smtp, SIGNAL(status(QString)), this, SLOT(mailSent(QString)));


    smtp->sendMail("ilyes_test",ui->lineEdit_mail->text(),"Reservation","Reservation confirmée");
    QMessageBox::information(nullptr, QObject::tr("SENT"),
                                         QObject::tr("Email Sent Successfully.\n"
                                                     "Click Cancel to exit."), QMessageBox::Cancel);

    // Rafraîchir l'affichage de la table après réservation
    ui->tableView->setModel(atelier.afficher());
    } else
    {
        // Échec de la réservation
        QMessageBox::critical(this, "Error", "La réservation a échoué. Équipement non disponible ou erreur.");
    }
}

void MainWindow::on_pushButtonajouterfournisseurs_clicked()
{
    fournisseurs fournis(ui->LineEditidFournisseur->text().toInt(),ui->lineEditnom->text(),ui->lineEditprenom->text(),ui->lineEditmail->text(),ui->lineEdittel->text().toInt(),ui->dateEditdateachat->text(),ui->comboBox_3->currentText());

        bool test= fournis.ajouterFournisseurs();
        ui->tableViewfourn->setModel(fournis.AfficherFournisseurs()); //mise lel table view
}


void MainWindow::on_pushButtonajouterfournisseurs_2_clicked()
{
    bool    test=fourn.ModifierFournisseurs(ui->LineEditidFournisseur_2->text().toInt(),ui->lineEditnom_2->text(),ui->lineEditprenom_2->text(),ui->lineEditmail_2->text(),ui->lineEdittel_2->text().toInt(),ui->dateEditdateachat_2->text()) ;
          if (test)
          {

                  ui->tableViewfourn->setModel(fourn.AfficherFournisseurs());
              QMessageBox::information(nullptr,QObject::tr("OK"),
                                   QObject::tr("modification établie"),
                                   QMessageBox::Ok);}
          else{
          QMessageBox::critical(nullptr,QObject::tr("ERROR404"),
                                  QObject::tr("modification non établie"),
                                  QMessageBox::Cancel);}
}


void MainWindow::on_pushButtonajouterfournisseurs_5_clicked()
{
    bool test=fourn.SupprimerFournisseurs(ui->LineEditidFournisseur_5->text().toInt());
    if(test)
    {ui->tableViewfourn->setModel(fourn.AfficherFournisseurs());//actualisation taa afficher



        QMessageBox::information(nullptr,QObject::tr("ok"),
                                     QObject::tr("suppression succful .\n"),
                    QMessageBox::Cancel);
        }

        else
            QMessageBox::critical(nullptr,QObject::tr("supprimer not open"),
                                    QObject::tr("click cancel to exist"),
                                    QMessageBox::Cancel);
}

void MainWindow::on_pushButton_2_clicked()
{
    ui->tableViewfourn->setModel(fourn.trieparnom());

}

void MainWindow::on_pushButton_4_clicked()
{
    ui->tableViewfourn->setModel(fourn.trieparprenom());

}

void MainWindow::on_pushButton_5_clicked()
{
    ui->tableViewfourn->setModel(fourn.trieparid());

}

void MainWindow::on_pushButton_PDF_clicked()
{
    QString strStream;
               QTextStream out(&strStream);


       QString fileName = QFileDialog::getSaveFileName((QWidget* )0, "Export PDF", QString(), "*.pdf");
       if (QFileInfo(fileName).suffix().isEmpty()) { fileName.append(".pdf"); }

       QPrinter printer(QPrinter::PrinterResolution);
       printer.setOutputFormat(QPrinter::PdfFormat);
       printer.setPaperSize(QPrinter::A4);
       printer.setOutputFileName(fileName);
       const int rowCount = ui->tableViewfourn->model()->rowCount();
       const int columnCount = ui->tableViewfourn->model()->columnCount();
       QString TT = QDate::currentDate().toString("yyyy/MM/dd");
       out <<"<html>\n"
             "<head>\n"
              "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           << "<title>ERP - Liste des Fournisseurs <title>\n "
           << "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<h1 style=\"text-align: center;\"><strong> Liste des fournisseurs </strong></h1>"
           "<h5 style=\"text-align: center;\">Le : "+TT+"</h5>"
           "<br>\n"
           "<table style=\"text-align: center; font-size: 12;\" border=1>\n "
             "</br> </br>";
       // headers
       out << "<thead><tr bgcolor=#d6e5ff>";
       for (int column = 0; column < columnCount; column++)
           if (!ui->tableViewfourn->isColumnHidden(column))
               out << QString("<th>%1</th>").arg(ui->tableViewfourn->model()->headerData(column, Qt::Horizontal).toString());
       out << "</tr></thead>\n";

       // data table
       for (int row = 0; row < rowCount; row++) {
           out << "<tr>";
           for (int column = 0; column < columnCount; column++) {
               if (!ui->tableViewfourn->isColumnHidden(column)) {
                   QString data =ui->tableViewfourn->model()->data(ui->tableViewfourn ->model()->index(row, column)).toString().simplified();
                   out << QString("<td bkcolor=0>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
               }
           }
           out << "</tr>\n";
       }
       out <<  "</table>\n"
           "</body>\n"
           "</html>\n";

       QTextDocument doc;
       doc.setHtml(strStream);
       doc.print(&printer);
}

void MainWindow::on_pushButton_8_clicked()
{
    QSqlQueryModel * model= new QSqlQueryModel();
                                    model->setQuery("select * from fournisseurs where sexe = 'homme' ");
                                    float e=model->rowCount();
                                    model->setQuery("select * from fournisseurs where sexe = 'femme' ");
                                    float ee=model->rowCount();
                                    float total=e+ee;
                                    QString a=QString("homme"+QString::number((e*100)/total,'f',2)+"%" );
                                    QString b=QString("femme"+QString::number((ee*100)/total,'f',2)+"%" );
                                    QPieSeries *series = new QPieSeries();
                                    series->append(a,e);
                                    series->append(b,ee);
                            if (e!=0)
                            {QPieSlice *slice = series->slices().at(0);
                             slice->setLabelVisible();
                             slice->setPen(QPen());}
                            if ( ee!=0)
                            {
                                     // Add label, explode and define brush for 2nd slice
                                     QPieSlice *slice1 = series->slices().at(1);
                                     //slice1->setExploded();
                                     slice1->setLabelVisible();
                            }
                                    // Create the chart widget
                                    QChart *chart = new QChart();
                                    // Add data to chart with title and hide legend
                                    chart->addSeries(series);
                                    chart->setTitle("Pourcentage des hommes et des femmes: nombre total des fournisseurs : "+ QString::number(total));
                                    chart->legend()->hide();
                                    // Used to display the chart
                                    QChartView *chartView = new QChartView(chart);
                                    chartView->setRenderHint(QPainter::Antialiasing);
                                    chartView->resize(1000,500);
                                    chartView->show();
}

void MainWindow::on_envoyer_clicked()
{
    connect(ui->envoyer, SIGNAL(clicked()),this, SLOT(sendMail()));

}
void MainWindow::sendMail()
{
    Smtp* smtp = new Smtp("yassin.boudhraa@esprit.tn", "vyezikjiszzqowfj","smtp.gmail.com",465,30000);
    connect(smtp, SIGNAL(status(QString)), this, SLOT(mailSent(QString)));
    smtp->sendMail("promotion", ui->lineEdit_10->text() , ui->lineEdit_9->text(),ui->textEdit->toPlainText());
}

void MainWindow::on_lineEdit_textChanged(const QString &arg1)
{
    QSqlQueryModel *model= new QSqlQueryModel();
    QSqlQuery   *query= new QSqlQuery();
    query->prepare("SELECT * FROM fournisseurs WHERE idfournisseurs  LIKE'"+arg1+"%' or nom LIKE'"+arg1+"%' or prenom LIKE'"+arg1+"%' or tel LIKE'"+arg1+"%'");
     query->exec();
     if (query->next()) {
     model->setQuery(*query);
     ui->tableViewfourn->setModel(model);
     }
     else {
         QMessageBox::critical(nullptr, QObject::tr("SEARCH"),
                         QObject::tr("NO MATCH FOUND !!\n"
                                     "Click Cancel to exit."), QMessageBox::Cancel);
      ui->lineEdit->clear();
}
}

void MainWindow::on_pushButton_statistique_clicked()
{

    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from ATELIEREQUIPEMENT where DISPONIBILITE='oui'");
    float id = model->rowCount();
    model->setQuery("select * from ATELIEREQUIPEMENT where DISPONIBILITE='non' ");
    float idd = model->rowCount();
    float total = id + idd;

    QString a = QString("disponible " + QString::number((id * 100) / total, 'f', 2) + "%");
    QString b = QString("pas disponible " + QString::number((idd * 100) / total, 'f', 2) + "%");

    // Create the pie chart series
    QPieSeries *series = new QPieSeries();

    // Append data and set custom colors for each slice
    QPieSlice *slice1 = series->append(a, id);
    slice1->setBrush(QColor("#3498db"));  // Set color for the first slice

    QPieSlice *slice2 = series->append(b, idd);
    slice2->setBrush(QColor("#2ecc71"));  // Set color for the second slice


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

    // Create the chart widget
    QChart *chart = new QChart();

    // Add the series to the chart
    chart->addSeries(series);

    // Set the chart title and hide the legend
    chart->setTitle("Pourcentage de disponibilite  " );
    chart->legend()->hide();

    // Create the chart view
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->resize(1000, 500);
    chartView->show();
}
