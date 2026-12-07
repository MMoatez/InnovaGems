#ifndef PASSWORD_H
#define PASSWORD_H

#include <QDialog>

namespace Ui {
class password;
}

class password : public QDialog
{
    Q_OBJECT

public:
    explicit password(QWidget *parent = nullptr);
    ~password();
 QString getverify_id() const;
  QString getverify_reponse() const;
   QString getverify_question() const;
    QString getverify_login() const;
    void setquestion(QString ques) const;
    int test;
    int  gettest() const;
private slots:
    void on_buttonBox_accepted();

    void on_pushButton_clicked();

private:
    Ui::password *ui;
};

#endif // PASSWORD_H
