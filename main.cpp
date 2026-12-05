#include "mainwindow.h"
#include "database.h"
#include <QApplication>
#include <QMessageBox>
#include <exception>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString dbPath = QCoreApplication::applicationDirPath() + "/dragonEndPOS.sqlite3";
    if (!Database::open(dbPath)) {
        QMessageBox::critical(nullptr, "DragonEndPOS", "Could not open the database:\n" + Database::lastError());

        return 1;
    }

    try {
        MainWindow w;
        w.show();
        return a.exec();
    } catch (const std::exception &e) {
        QMessageBox::critical(nullptr, "DragonEndPOS", QString::fromUtf8(e.what()));
        return 1;
    }
}
