#include "connection.h"

Connection::Connection()
{

}

bool Connection::createconnect()
{bool test=false;
QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
db.setDatabaseName("base_f");
db.setUserName("Moatez");//inserer nom de l'utilisateur
db.setPassword("esprit37");//inserer mot de passe de cet utilisateur


if (db.open())
test=true;





    return  test;
}
