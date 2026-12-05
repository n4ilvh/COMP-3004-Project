#include "viewreadypickup.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QStringList>

ViewReadyPickup::ViewReadyPickup(QWidget *parent)
    : FeaturePage("Orders Ready for Pickup", parent)
{
    m_message = new QLabel(this);
    m_table = new QTableWidget(0, 4, this);
    m_table->setHorizontalHeaderLabels({"Order Number", "Customer Name", "Items Purchased", "Order Date and Time"});
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    auto *refreshButton = new QPushButton("Refresh", this);
    connect(refreshButton, &QPushButton::clicked, this, &ViewReadyPickup::refresh);
    contentLayout()->addWidget(m_message);
    contentLayout()->addWidget(m_table);
    contentLayout()->addWidget(refreshButton);
}

void ViewReadyPickup::refresh()
{
    m_table->setRowCount(0);
    QList<Order> orders;
    QString error;
    if (!m_control.loadOrders(orders, error)) {
        m_message->setText("Unable to load orders: " + error);
        return;
    }
    m_message->setText(orders.isEmpty() ? QString("No orders ready for pickup.")
                       : QString("%1 order(s) ready for pickup.").arg(orders.size()));
    for (const Order &order : orders) {
        QStringList items;
        for (const OrderLine &line : order.lines())
            items << QString("%1 x %2").arg(line.quantity).arg(line.itemName);
        const int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(order.orderNumber())));
        m_table->setItem(row, 1, new QTableWidgetItem(order.customerName()));
        m_table->setItem(row, 2, new QTableWidgetItem(items.join("\n")));
        m_table->setItem(row, 3, new QTableWidgetItem(order.placedAtText()));
    }
    m_table->resizeRowsToContents();
}
