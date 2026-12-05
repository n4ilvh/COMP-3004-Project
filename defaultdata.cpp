#include "defaultdata.h"
#include "systemdata.h"
#include "customer.h"
#include "staff.h"
#include "database.h"
#include "userdao.h"
#include <stdexcept>

#include <vector>
#include <QHash>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <algorithm>

namespace {

// ---------- Menu ----------
void loadMenu(Menu &menu)
{
    QHash<int, MenuItem> byId;

    QSqlQuery items(Database::connection());
    items.exec("SELECT item_id, name, category, price_cents FROM menu_item ORDER BY item_id");
    while (items.next())
        byId.insert(items.value(0).toInt(),
                    MenuItem(items.value(1).toString(),
                             items.value(2).toString(),
                             items.value(3).toInt() / 100.0));

    QSqlQuery ings(Database::connection());
    ings.exec("SELECT item_id, ingredient_id, quantity "
              "FROM menu_item_ingredient ORDER BY item_id, ingredient_id");

    while (ings.next()) {
        auto it = byId.find(ings.value(0).toInt());
        if (it == byId.end())
            continue;
        const int id = ings.value(1).toInt();
        if (id <1 || id > 21)
            continue;
        it->addIngredient(static_cast<Ingredient>(id - 1), ings.value(2).toInt());
    }

    QList<int> ids = byId.keys();
    std::sort(ids.begin(), ids.end());
    for (int id : ids)
        menu.addItem(*byId.constFind(id));
}

// Restore existing orders without applying their balance effects again.
void loadOrders(SystemData &data)
{
    QSqlQuery q(Database::connection());
    if (!q.exec("SELECT o.order_number, u.username, u.name, o.source, o.placed_at, "
                "o.status, o.points_used, o.credit_used_cents, o.points_earned, o.picked_up_at "
                "FROM orders o JOIN user u ON u.user_id=o.customer_id "
                "ORDER BY CASE WHEN o.status IN ('Picked Up','Cancelled') THEN 0 ELSE 1 END, o.placed_at, o.order_number"))
        throw std::runtime_error(q.lastError().text().toStdString());
    int nextNumber = 1001;
    while (q.next()) {
        auto *customer = dynamic_cast<Customer *>(data.findUser(q.value(1).toString()));
        if (!customer) throw std::runtime_error("Order customer missing");
        Order order(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                    q.value(3).toString() == "Online" ? OrderType::Online : OrderType::InPerson,
                    QDateTime::fromString(q.value(4).toString(), "yyyy-MM-dd:HH:mm"));
        QSqlQuery lines(Database::connection());
        lines.prepare("SELECT item_name, quantity, unit_price_cents FROM order_line "
                      "WHERE order_number=:number ORDER BY line_no");
        lines.bindValue(":number", order.orderNumber());
        if (!lines.exec()) throw std::runtime_error(lines.lastError().text().toStdString());
        while (lines.next())
            order.addLine(lines.value(0).toString(), lines.value(1).toInt(), lines.value(2).toInt()/100.0);
        order.applyPayment(q.value(6).toInt(), q.value(7).toInt()/100.0);
        order.setLoyaltyPointsEarned(q.value(8).toInt());
        const QString status = q.value(5).toString();
        if (status == "Completed") order.setStatus(OrderStatus::Completed);
        else if (status == "Picked Up") order.setStatus(OrderStatus::PickedUp);
        else if (status == "Cancelled") order.setStatus(OrderStatus::Cancelled);
        order.setPickedUpAt(QDateTime::fromString(q.value(9).toString(), "yyyy-MM-dd:HH:mm"));
        customer->setCurrentOrder(order);
        if (status == "Picked Up" || status == "Cancelled") customer->closeCurrentOrder();
        else if (status == "In Progress") data.orderQueue().enqueue(order);
        nextNumber = std::max(nextNumber, order.orderNumber()+1);
    }
    data.setNextOrderNumber(nextNumber);
}
} // namespace

void DefaultData::load(SystemData &data)
{
    loadMenu(data.menu());
    if (!UserDao::loadUsers(data)) throw std::runtime_error(UserDao::lastError().toStdString());
    loadOrders(data);
}
