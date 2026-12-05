#include "readypickupcontrol.h"
#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

bool ReadyPickupControl::loadOrders(QList<Order> &orders, QString &error) const
{
    orders.clear();
    error.clear();
    QSqlQuery query(Database::connection());
    if (!query.exec("SELECT o.order_number, u.username, u.name, o.source, "
                    "o.placed_at, o.points_used, o.credit_used_cents, o.points_earned "
                    "FROM orders o JOIN user u ON u.user_id = o.customer_id "
                    "WHERE o.status = 'Completed' ORDER BY o.placed_at, o.order_number")) {
        error = query.lastError().text();
        return false;
    }
    while (query.next()) {
        Order order(query.value(0).toInt(), query.value(1).toString(),
                    query.value(2).toString(),
                    query.value(3).toString() == "Online" ? OrderType::Online : OrderType::InPerson,
                    QDateTime::fromString(query.value(4).toString(), "yyyy-MM-dd:HH:mm"));
        QSqlQuery lines(Database::connection());
        lines.prepare("SELECT item_name, quantity, unit_price_cents FROM order_line "
                      "WHERE order_number = :number ORDER BY line_no");
        lines.bindValue(":number", order.orderNumber());
        if (!lines.exec()) {
            error = lines.lastError().text();
            orders.clear();
            return false;
        }
        while (lines.next()) {
            order.addLine(lines.value(0).toString(), lines.value(1).toInt(),
                          lines.value(2).toInt() / 100.0);
        }
        order.applyPayment(query.value(5).toInt(), query.value(6).toInt() / 100.0);
        order.setLoyaltyPointsEarned(query.value(7).toInt());
        order.setStatus(OrderStatus::Completed);
        orders.append(order);
    }
    return true;
}
