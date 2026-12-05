#ifndef READYPICKUPCONTROL_H
#define READYPICKUPCONTROL_H
#include "order.h"
class ReadyPickupControl {
public:
    bool loadOrders(QList<Order> &orders, QString &error) const;
};
#endif
