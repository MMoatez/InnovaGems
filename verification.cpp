#include "verification.h"
#include "ui_verification.h"
#include "QDebug"

verification::verification(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::verification)
{
    ui->setupUi(this);
}

verification::~verification()
{
    delete ui;
}
QString verification::getverify_question() const
{
    return ui->verify_question->text();
}
QString verification::getverify_reponse() const
{
    return ui->verify_reponse->text();
}

void verification::setverify_question(QString var) {

    ui->verify_question->setText(var);

}  ;
void verification::on_buttonBox_accepted()
{
    qDebug() << "Accepted";
     accept(); // This will close the dialog
}
