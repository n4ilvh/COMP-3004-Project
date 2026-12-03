#ifndef ORDERDAO_H
#define ORDERDAO_H

#include <QDateTime>
#include <QString>

class Order;

namespace OrderDao {
// Saves the cancelled order, its refund and the customer's new balances in one transaction.
bool saveCancellation(const Order &order, const QDateTime &cancelledAt, const QString &username,
                      int loyaltyPoints, double accountCredit);
QString lastError();
}

#endif // ORDERDAO_H
