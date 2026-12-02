#ifndef PICKUPORDERCONTROL_H
#define PICKUPORDERCONTROL_H

#include <QString>
#include "order.h"

class PickupOrderControl
{
public:
    PickupOrderControl() = default;

    bool markOrderPickedUp(Order &order);

    QString lastError() const {
        return m_lastError;
    }

private:
    QString m_lastError;
};

#endif // PICKUPORDERCONTROL_H
