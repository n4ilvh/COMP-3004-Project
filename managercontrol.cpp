#include "managercontrol.h"

#include "database.h"
#include "menu.h"
#include "systemdata.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QtMath>

ManagerControl::ManagerControl(SystemData &data) : m_data(data)
{

}

bool ManagerControl::changePrice(int itemId, const QString &itemName, double newPrice, QString *error){
    if (newPrice <= 0.0){
        if (error)
            *error = "Cannot make price $0.00, change discarded.";
        return false;
    }

    const int cents = qRound(newPrice * 100);

    QSqlQuery query(Database::connection());
    query.prepare("UPDATE menu_item SET price_cents = :c WHERE item_id = :id");
    query.bindValue(":c", cents);
    query.bindValue(":id", itemId);

    if (!query.exec()) {
        if(error)
            *error = "The price could not be saved:\n" + query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() != 1) {
        if(error)
            *error = "That menu item no longer exists. Please reload the menu and try again.";
        return false;
    }

    m_data.menu().setPrice(itemName, cents / 100.0);
    return true;
}
