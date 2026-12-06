#include "viewreadypickupcontrol.h"
#include "systemdata.h"
#include "customer.h"
#include <algorithm>

ViewReadyPickupControl::ViewReadyPickupControl(const SystemData &data)
    : m_data(data)
{
}

bool ViewReadyPickupControl::loadOrders(QList<Order> &orders, QString &error) const
{
    orders.clear();
    error.clear();

    for (const auto &user : m_data.users()){
        auto *customer = dynamic_cast<Customer *>(user.get());

        if (!customer){
            continue;
        }

        Order *current = customer->currentOrder();

        if (current && current->status() == OrderStatus::Completed){
            orders.append(*current);
        }

    }

    std::sort(orders.begin(), orders.end(), [](const Order &a, const Order &b){
        return a.placedAt() < b.placedAt();
    });
    return true;
}
