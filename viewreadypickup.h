#ifndef VIEWREADYPICKUP_H
#define VIEWREADYPICKUP_H
#include "featurepage.h"
#include "readypickupcontrol.h"
class QTableWidget;
class QLabel;
class ViewReadyPickup : public FeaturePage {
    Q_OBJECT
public:
    explicit ViewReadyPickup(QWidget *parent = nullptr);
    void refresh() override;

signals:
    void pickupRequested(int orderNumber);
private:
    ReadyPickupControl m_control;
    QTableWidget *m_table;
    QLabel *m_message;
};
#endif
