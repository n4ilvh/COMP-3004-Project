#include "database.h"
#include <QSqlError>
#include <QSqlQuery>

namespace {
    const char *kConnectionName = "dragonend";
    QString g_lastError;
}

namespace Database {
bool open(const QString &filePath){
   QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", kConnectionName);
   db.setDatabaseName(filePath);

   if(!db.open()) {
       g_lastError = db.lastError().text();
       return false;
   }

   QSqlQuery pragma(db);
   if(!pragma.exec("PRAGMA foreign_keys = ON;")){
       g_lastError = pragma.lastError().text();
       return false;
   }
   return true;
}

void close(){
    {
        QSqlDatabase db = QSqlDatabase::database(kConnectionName, false);
        if(db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(kConnectionName);
}

QSqlDatabase connection(){
    return QSqlDatabase::database(kConnectionName, false);
}

QString lastError(){
    return g_lastError;
}

}
