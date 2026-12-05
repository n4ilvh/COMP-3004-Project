#include "pickupordercontrol.h"
#include "database.h"
#include "systemdata.h"
#include "customer.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QVariant>

bool PickupOrderControl::markOrderPickedUp(Order &order)
{
    m_lastError.clear();

    // Only completed orders can be picked up
    if (order.status() != OrderStatus::Completed) {
        m_lastError = "Only completed orders can be picked up.";
        return false;
    }

    QSqlDatabase db = Database::connection();

    if (!db.isOpen()) {
        m_lastError = "Database connection is not open.";
        return false;
    }

    // Record the pickup date and time
    QDateTime pickupTime = QDateTime::currentDateTime();

    if (!pickupTime.isValid()) {
        m_lastError = "Invalid pickup date and time.";
        return false;
    }

    QString timestamp =
        pickupTime.toString("yyyy-MM-dd:HH:mm");

    Order updated = order;
    if (!updated.markPickedUp(pickupTime)) {
        m_lastError = "Invalid pickup transition.";
        return false;
    }

    // Prepare the database update
    QSqlQuery query(db);

    if (!query.prepare(
        "UPDATE orders "
        "SET status = :newStatus, "
        "picked_up_at = :pickupTime "
        "WHERE order_number = :orderNumber "
        "AND status = :currentStatus "
        "AND customer_id = (SELECT user_id FROM user WHERE username = :username)"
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

    query.bindValue(":username", order.customerUsername());

    // Save the changes to SQLite
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }

    // Ensure exactly one order was updated
    if (query.numRowsAffected() != 1) {
        m_lastError =
            "Order not found or no longer ready for pickup.";
        return false;
    }

    // Synchronize the in-memory order with the database
    order = updated;
    return true;
}

// The cashier acts on the shared customer order, not a temporary list copy.
bool PickupOrderControl::markOrderPickedUp(SystemData &data, int orderNumber)
{
    m_lastError.clear();
    for (const auto &user : data.users()) {
        auto *customer = dynamic_cast<Customer *>(user.get());
        if (!customer)
            continue;
        Order *current = customer->currentOrder();
        if (!current || current->orderNumber() != orderNumber)
            continue;

        // SQLite is authoritative. A stale In Progress copy may only be
        // advanced if the guarded SQL update finds a Completed database row.
        Order candidate = *current;
        if (candidate.status() == OrderStatus::InProgress)
            candidate.setStatus(OrderStatus::Completed);
        if (!markOrderPickedUp(candidate))
            return false;

        *current = candidate;
        customer->closeCurrentOrder();
        data.orderQueue().remove(orderNumber);
        return true;
    }
    m_lastError = "No matching current customer order. Refresh or restart the application.";
    return false;
}
