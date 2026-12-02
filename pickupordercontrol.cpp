#include "pickupordercontrol.h"
#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QVariant>

bool PickupOrderControl::markOrderPickedUp(Order &order)
{
    m_lastError.clear();

    // Only completed orders can be picked up.
    if (order.status() != OrderStatus::Completed) {
        m_lastError = "Only completed orders can be picked up.";
        return false;
    }

    // Retrieve the existing database connection.
    QSqlDatabase db = Database::connection();

    if (!db.isOpen()) {
        m_lastError = "Database connection is not open.";
        return false;
    }

    // Record the pickup date and time.
    QDateTime pickupTime = QDateTime::currentDateTime();

    if (!pickupTime.isValid()) {
        m_lastError = "Invalid pickup date and time.";
        return false;
    }

    QString timestamp =
        pickupTime.toString("yyyy-MM-dd:HH:mm");

    // Prepare the database update.
    QSqlQuery query(db);

    if (!query.prepare(
        "UPDATE orders "
        "SET status = :newStatus, "
        "picked_up_at = :pickupTime "
        "WHERE order_number = :orderNumber "
        "AND status = :currentStatus"
    )) {
        m_lastError = query.lastError().text();
        return false;
    }

    query.bindValue(":newStatus",
                    QVariant(toString(OrderStatus::PickedUp)));

    query.bindValue(":pickupTime",
                    QVariant(timestamp));

    query.bindValue(":orderNumber",
                    QVariant(order.orderNumber()));

    query.bindValue(":currentStatus",
                    QVariant(toString(OrderStatus::Completed)));

    // Save the changes to SQLite.
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }

    // Ensure exactly one order was updated.
    if (query.numRowsAffected() != 1) {
        m_lastError =
            "Order not found or no longer ready for pickup.";
        return false;
    }

    // Synchronize the in-memory order with the database.
    return order.markPickedUp(pickupTime);
}
