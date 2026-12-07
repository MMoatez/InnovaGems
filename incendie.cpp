#include "incendie.h"
#include "ui_incendie.h"
#include <QTimer>
#include <QDialog>
#include <QDebug>



incendie::incendie(QDialog *parent) :
    QDialog(parent),
    ui(new Ui::incendie)
{
    ui->setupUi(this);
    ui->tableView_date->setModel(afficher());

    int ret=Ar.connect_arduino();
    switch(ret)
    {
    case(0):qDebug()<<"arduino is available and connected to :"<<Ar.getarduino_port_name();
        break ;
    case(1):qDebug()<<"arduino is available and connected to :"<<Ar.getarduino_port_name();
        break ;
    case(-1):qDebug()<<"arduino is not available";
    }

    ui->label_1->setText("OFF");

}




incendie::~incendie()
{
    delete ui;
}



int incendie::lire_flamme()
{

        int data1 = 0;

        if (Ar.write_to_arduino("1") == -1) {
            qDebug() << "Erreur lors de l'écriture vers le port série.";
            return data1;
        }

        do {
            Ar.getSerialPort()->waitForReadyRead();
        } while (Ar.getSerialPort()->bytesAvailable() != 2);

        QByteArray data = Ar.read_from_arduino();
        if (!data.isEmpty()) {
            if (data == "10") {
                data1 = 1;
            } else if (data == "20") {
                data1 = 0;
            }
        } else {
            qDebug() << "Erreur lors de la lecture depuis le port série.";
        }

        return data1;
    }




void incendie::flamme()
{

{   int  flamme = lire_flamme();


   if (( flamme == 1 ) && (test==0) )
    {
       Ar.write_to_arduino("2") ;
       ui->label_1->setText("ON");
       QTime Time  =QTime::currentTime() ;
       Date1 = Time.toString("H:m:s a") ;
       test=1 ;

    }

   else if ((flamme == 0  ) && (test==1) )
    {
       Ar.write_to_arduino("3") ;
       QTime Time  =QTime::currentTime() ;
       Date2 = Time.toString("H:m:s a") ;
       ui->label_1->setText("OFF");

       ajouter() ;
       ui->tableView_date->setModel(afficher());


       test=0 ;

    }
}
}


void incendie::on_commencer_clicked()
{

    QTimer *timer = new QTimer(this) ;
    connect(timer,SIGNAL(timeout()),this,SLOT(flamme()) ) ;
    //flamme();
    timer->start(500);


}



bool incendie::ajouter()
{

    QSqlQuery query;

    query.prepare("insert into ATELIEREQUIPEMENT (DATE_INCENDIE, DATE_ARRET ) values (:DATE_INCENDIE, :DATE_ARRET)" );
    query.bindValue(":DATE_INCENDIE", Date1);
    query.bindValue(":DATE_ARRET", Date2);

    return query.exec();



};

QSqlQueryModel * incendie:: afficher()
{

    QSqlQueryModel * model=new QSqlQueryModel();
    model->setQuery("select DATE_INCENDIE, DATE_ARRET from ATELIEREQUIPEMENT" );
    return model;
};



bool incendie::supprimerTout()
{
    QSqlQuery query;
    query.prepare("delete  from ATELIEREQUIPEMENT");


    return query.exec();

}




void incendie::on_supprimer_date_clicked()
{
    supprimerTout() ;
    ui->tableView_date->setModel(afficher());
}
