#include "managercontrol.h"

#include "database.h"
#include "menu.h"
#include "systemdata.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QtMath>
#include <cmath>
#include <limits>

ManagerControl::ManagerControl(SystemData &data) : m_data(data)
{

}

bool ManagerControl::changePrice(int itemId, const QString &itemName, double newPrice, QString *error){
    if (!std::isfinite(newPrice) || newPrice <= 0.0 ||
        newPrice > std::numeric_limits<int>::max() / 100.0 ||
        std::abs(newPrice * 100.0 - std::round(newPrice * 100.0)) > 1e-7) {
        if (error)
            *error = "Price must be positive and have at most two decimal places.";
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
