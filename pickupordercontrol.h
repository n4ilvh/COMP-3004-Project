#ifndef PICKUPORDERCONTROL_H
#define PICKUPORDERCONTROL_H

#include <QString>
#include "order.h"

class SystemData;

class PickupOrderControl
{
public:
    PickupOrderControl() = default;

    bool markOrderPickedUp(Order &order);
    bool markOrderPickedUp(SystemData &data, int orderNumber);

    QString lastError() const {
        return m_lastError;
    }

private:
    QString m_lastError;
};

#endif // PICKUPORDERCONTROL_H
