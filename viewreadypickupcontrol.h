#ifndef VIEWREADYPICKUPCONTROL_H
#define VIEWREADYPICKUPCONTROL_H

#include "order.h"
#include <QList>
#include <QString>

class SystemData;

class ViewReadyPickupControl {
    public:
        explicit ViewReadyPickupControl(const SystemData &data);
        bool loadOrders(QList<Order> &orders, QString &error) const;

   private:
        const SystemData &m_data;

};

#endif // VIEWREADYPICKUPCONTROL_H
