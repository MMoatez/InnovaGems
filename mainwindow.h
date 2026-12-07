#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "client.h"
#include <arduino.h>
#include "incendie.h"
#include "entrepot.h"
#include "QMessageBox"
#include <QSqlRecord>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QSerialPort>
#include "employe.h"
#include "atelier.h"
#include "fournisseurs.h"
namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    Employe EM;
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pb_ajouter_clicked();

    void on_pb_supprimer_clicked();

    void on_pb_modifier_clicked();

  //  void on_pushButton_clicked();   //tri    // button tri nahitha

    void on_PDF_clicked();

    void on_tab_client_3_clicked(const QModelIndex &index);  //selection

    void on_recherche_clicked();

    void on_qrcode_clicked();

    void on_stat_clicked();



    void on_comboBox_activated();



    void on_pushButton_3_clicked();

   // void on_le_id_supp_cursorPositionChanged(int arg1, int arg2);

    void on_le_id_supp_textEdited(const QString &text);

    void on_arduino_clicked();
    //walide
    void updateSearch();
    void checkCodeFromArduino();
    //void checkCodeFromArduino();
    bool verifyCodeInDatabase(const QString& code);
    bool updateCodeInDatabase(const QString& oldCode, const QString& newCode);

    void on_pushButtonAjouterEntrepot_clicked();

    void on_tableViewEntrepot_clicked(const QModelIndex &index);

    void on_pushButtonModif_clicked();

    void on_pushButtonSupprimer_clicked();

    void on_stat_2_clicked();

    void on_pushButtonPDF_clicked();

    void on_triertab_clicked();

    void on_pushButton_ajouter_clicked();
    //ahlem
    void update_label();
    void on_pushButton_generateStatistics_clicked();

    void on_pushButton_6_clicked();

    void on_on_pdf_clicked_clicked();

    void on_tableViewEMP_clicked(const QModelIndex &index);

    void on_pushButton_supp_clicked();

    void on_pushButton_trierParNom_clicked();

    void on_lineEdit_13_textEdited(const QString &arg1);

    void on_pushButton_modifier_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_ajouter_2_clicked();

    void on_pushButton_modifier_2_clicked();

    void on_pushButton_triID_clicked();

    void on_pushButton_triNom_clicked();

    void on_pushButton_triCout_clicked();

    void on_search_textChanged(const QString &arg1);

    void on_pushButton_supprimer_clicked();

    void on_pushButton_genererPDF_clicked();
    void populatePieChart();
    void on_pushButton_reserver_clicked();

    void on_pushButtonajouterfournisseurs_clicked();

    void on_pushButtonajouterfournisseurs_2_clicked();

    void on_pushButtonajouterfournisseurs_5_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_PDF_clicked();

    void on_pushButton_8_clicked();

    void on_envoyer_clicked();
    void sendMail();
    void on_lineEdit_textChanged(const QString &arg1);

    void on_pushButton_statistique_clicked();

private:
    Ui::MainWindow *ui;
    client c;
    arduino A ;
    QByteArray data;

    Entrepot Ent;
    QProgressBar *progressBar = new QProgressBar(this);
    QString currentSortCriteria;
        Qt::SortOrder currentSortOrder;
        QChartView* chartView ;
    Employe em;
    //arduino Ar;
    Atelier Ate;
      fournisseurs fourn;

};

#endif // MAINWINDOW_H
