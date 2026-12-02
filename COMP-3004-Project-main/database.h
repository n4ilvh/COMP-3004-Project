#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

namespace Database {
    bool open(const QString &filePath);
    void close();
    QSqlDatabase connection();
    QString lastError();
}

#endif // DATABASE_H
