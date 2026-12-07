#include "password.h"
#include "ui_password.h"
#include "QDebug"

password::password(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::password)
{
    ui->setupUi(this);
    test=0;
}

password::~password()
{
    delete ui;
}

void password::on_buttonBox_accepted()
{
    qDebug() << "Accepted";
     accept(); // This will close the dialog
}
QString password::getverify_id() const
{
    return ui->verify_id->text();
}


void password::on_pushButton_clicked()
{test=1;

}
