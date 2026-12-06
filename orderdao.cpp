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

bool saveNewOrder(const Order &order, const QString &username)
{
    QSqlDatabase db = Database::connection();
    if (!db.transaction()){
        g_lastError = db.lastError().text();
        return false;
    }

    QSqlQuery insert (db);
    insert.prepare("INSERT INTO orders (order_number, customer_id, source, status, placed_at, "
                   "subtotal_cents, tax_cents, final_total_cents, amount_charged_cents, "
                   "points_used, points_earned, credit_used_cents) "
                   "VALUES (:number, "
                   "(SELECT c.user_id FROM customer c JOIN user u on u.user_id = c.user_id "
                   "WHERE u.username = :username),  "
                   ":source, 'In Progress', :placed_at, :subtotal, :tax, :total, "
                   ":charged, :points, :earned, :credit)");

    insert.bindValue(":number", order.orderNumber());
    insert.bindValue(":username", username);
    insert.bindValue(":source", toString(order.type()));
    insert.bindValue(":placed_at", order.placedAtText());
    insert.bindValue(":subtotal", qRound64(order.subtotal()*100.0));
    insert.bindValue(":tax", qRound64(order.tax() * 100.0));
    insert.bindValue(":total", qRound64(order.finalPrice() * 100.0));
    insert.bindValue(":charged", qRound64(order.amountCharged() * 100.0));
    insert.bindValue(":points", order.loyaltyPointsUsed());
    insert.bindValue(":earned", order.loyaltyPointsEarned());
    insert.bindValue(":credit", qRound64(order.accountCreditUsed() * 100.0));

    if(!insert.exec())
        return fail(db, insert);

    int lineNo = 1;
    for (const OrderLine &line : order.lines()) {
        QSqlQuery row(db);
        row.prepare("INSERT INTO order_line (order_number, line_no, item_name, quantity, unit_price_cents) "
                    "VALUES (:number, :line_no, :item, :qty, :unit)");

        row.bindValue(":number", order.orderNumber());
        row.bindValue(":line_no", lineNo++);
        row.bindValue(":item", line.itemName);
        row.bindValue(":qty", line.quantity);
        row.bindValue(":unit", qRound64(line.unitPrice * 100.0));

        if(!row.exec())
            return fail(db, row);
    }

    if (order.amountCharged()>0.0){
        QSqlQuery payment(db);
        payment.prepare("INSERT INTO payment_transaction (order_number, type, amount_cents, method, occured_at) "
                        "VALUES (:number, 'Payment', :amount, 'Dragon Credit Card', :at)");
        payment.bindValue(":number", order.orderNumber());
        payment.bindValue(":amount", qRound64(order.amountCharged() * 100.0));
        payment.bindValue(":at", order.placedAtText());
        if (!payment.exec())
            return fail(db, payment);
    }

    QSqlQuery balances(db);
    balances.prepare("UPDATE customer SET loyalty_points = loyalty_points - :points, "
                     "account_credit_cents = account_credit_cents - :credit "
                     "WHERE user_id = (SELECT user_id FROM user WHERE username = :username)");
    balances.bindValue(":points", order.loyaltyPointsUsed());
    balances.bindValue(":credit", qRound64(order.accountCreditUsed() * 100.0));
    balances.bindValue(":username", username);
    if(!balances.exec())
        return fail(db, balances);
    if(balances.numRowsAffected() != 1){
        g_lastError = "Customer " + username + " was not found in the database.";
        db.rollback();
        return false;
    }
    if (!db.commit()){
        g_lastError=db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool saveCompletion(const Order &order, const QString &username)
{
    QSqlDatabase db = Database::connection();
    if(!db.transaction()){
        g_lastError = db.lastError().text();
        return false;
    }

    QSqlQuery update(db);
    update.prepare("UPDATE orders SET status = 'Completed', points_earned = :earned"
                   "WHERE order_number = :number AND status = 'In Progress'");

    update.bindValue(":earned", order.loyaltyPointsEarned());
    update.bindValue(":number", order.orderNumber());

    if (!update.exec()){
        return fail(db, update);
    }

    if(update.numRowsAffected() != 1){
        g_lastError =  "Order " + QString::number(order.orderNumber())
                + " was not found in the database or is no longer In Progress.";
        db.rollback();
        return false;
    }

    QSqlQuery balances(db);
    balances.prepare("UPDATE customer SET loyalty_points = loyalty_points + :earned "
                         "WHERE user_id = (SELECT user_id FROM user WHERE username = :username)");
    balances.bindValue(":earned", order.loyaltyPointsEarned());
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
