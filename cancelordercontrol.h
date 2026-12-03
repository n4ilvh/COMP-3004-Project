#ifndef CANCELORDERCONTROL_H
#define CANCELORDERCONTROL_H

#include <QString>

class Customer;
class SystemData;

struct CancelSummary {
    int orderNumber = 0;
    QString status;
    double creditRefunded = 0.0;   // amount charged, returned as account credit
    double creditRestored = 0.0;
    int pointsReturned = 0;
    int pointsRemoved = 0;         // earned points, only credited once the order was Completed
};

// Control class: cancels the customer's current online order.
class CancelOrderControl {
public:
    CancelOrderControl(SystemData &data, Customer &customer);

    bool canCancel(QString *reason = nullptr) const;
    CancelSummary summary() const;
    bool cancel(QString *error);

private:
    SystemData &m_data;
    Customer &m_customer;
};

#endif // CANCELORDERCONTROL_H
