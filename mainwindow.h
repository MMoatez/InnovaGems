#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "client.h"

namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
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

private:
    Ui::MainWindow *ui;
    client c;

};

#endif // MAINWINDOW_H
