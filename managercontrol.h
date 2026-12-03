#ifndef MANAGERCONTROL_H
#define MANAGERCONTROL_H

#include <QString>

class SystemData;


class ManagerControl
{
public:
    explicit ManagerControl(SystemData &data);
    bool changePrice(int itemId, const QString &itemName, double newPrice, QString *error);
private:
    SystemData &m_data;
};

#endif // MANAGERCONTROL_H
