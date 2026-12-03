#include "orderdao.h"
#include "database.h"
#include "order.h"
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
QString g_lastError;

bool fail(QSqlDatabase &db, const QSqlQuery &query)
{
    g_lastError = query.lastError().text();
    db.rollback();
    return false;
}
}

namespace OrderDao {
bool saveCancellation(const Order &order, const QDateTime &when, const QString &username,
                      int loyaltyPoints, double accountCredit)
{
    QSqlDatabase db = Database::connection();
    if (!db.transaction()) {
        g_lastError = db.lastError().text();
        return false;
    }

    const QString cancelledAt = when.toString("yyyy-MM-dd:HH:mm");

    QSqlQuery update(db);
    update.prepare("UPDATE orders SET status = 'Cancelled', cancelled_at = :at, points_earned = 0, "
                   "payment_status = 'Refunded' "
                   "WHERE order_number = :number AND status IN ('In Progress', 'Completed')");
    update.bindValue(":at", cancelledAt);
    update.bindValue(":number", order.orderNumber());
    if (!update.exec())
        return fail(db, update);

    if (update.numRowsAffected() == 0) {
        qWarning() << "Order" << order.orderNumber() << "is not in the database, only the balances were saved";
    } else if (order.amountCharged() > 0.0) {
        QSqlQuery refund(db);
        refund.prepare("INSERT INTO payment_transaction (order_number, type, amount_cents, method, occured_at) "
                       "VALUES (:number, 'Refund', :amount, "
                       "COALESCE((SELECT method FROM payment_transaction WHERE order_number = :paid "
                       "AND type = 'Payment' LIMIT 1), 'Dragon Credit Card'), :at)");
        refund.bindValue(":number", order.orderNumber());
        refund.bindValue(":amount", qRound64(order.amountCharged() * 100.0));
        refund.bindValue(":paid", order.orderNumber());
        refund.bindValue(":at", cancelledAt);
        if (!refund.exec())
            return fail(db, refund);
    }

    QSqlQuery balances(db);
    balances.prepare("UPDATE customer SET loyalty_points = :points, account_credit_cents = :credit "
                     "WHERE user_id = (SELECT user_id FROM user WHERE username = :username)");
    balances.bindValue(":points", loyaltyPoints);
    balances.bindValue(":credit", qRound64(accountCredit * 100.0));
    balances.bindValue(":username", username);
    if (!balances.exec())
        return fail(db, balances);
    if (balances.numRowsAffected() != 1) {
        g_lastError = "Customer " + username + " was not found in the database.";
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        g_lastError = db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

QString lastError() { return g_lastError; }
}
