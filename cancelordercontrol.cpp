#include "cancelordercontrol.h"
#include "customer.h"
#include "orderdao.h"
#include "systemdata.h"
#include <QDateTime>

CancelOrderControl::CancelOrderControl(SystemData &data, Customer &customer)
    : m_data(data), m_customer(customer)
{
}

bool CancelOrderControl::canCancel(QString *reason) const
{
    const Order *order = m_customer.currentOrder();
    QString why;
    if (!order)
        why = "You have no current order to cancel.";
    else if (order->type() != OrderType::Online)
        why = "In-person orders cannot be cancelled.";
    else if (order->status() != OrderStatus::InProgress && order->status() != OrderStatus::Completed)
        why = "Orders that are Picked Up or Cancelled cannot be cancelled.";

    if (reason)
        *reason = why;
    return why.isEmpty();
}

CancelSummary CancelOrderControl::summary() const
{
    CancelSummary summary;
    const Order *order = m_customer.currentOrder();
    if (!order)
        return summary;

    summary.orderNumber = order->orderNumber();
    summary.status = toString(order->status());
    summary.creditRefunded = order->amountCharged();
    summary.creditRestored = order->accountCreditUsed();
    summary.pointsReturned = order->loyaltyPointsUsed();
    if (order->status() == OrderStatus::Completed)
        summary.pointsRemoved = order->loyaltyPointsEarned();
    return summary;
}

bool CancelOrderControl::cancel(QString *error)
{
    if (!canCancel(error))
        return false;

    Order *order = m_customer.currentOrder();
    const CancelSummary s = summary();
    const int pointsChange = s.pointsReturned - s.pointsRemoved;
    const double creditChange = s.creditRefunded + s.creditRestored;

    Order cancelled = *order;
    cancelled.setStatus(OrderStatus::Cancelled);
    cancelled.setLoyaltyPointsEarned(0);

    if (!OrderDao::saveCancellation(cancelled, QDateTime::currentDateTime(), m_customer.username(),
                                    m_customer.loyaltyPoints() + pointsChange,
                                    Order::roundCents(m_customer.accountCredit() + creditChange))) {
        if (error)
            *error = "The order could not be cancelled.\n" + OrderDao::lastError();
        return false;
    }

    m_data.orderQueue().remove(order->orderNumber());
    *order = cancelled;
    m_customer.addLoyaltyPoints(pointsChange);
    m_customer.addAccountCredit(creditChange);
    m_customer.closeCurrentOrder();
    return true;
}
