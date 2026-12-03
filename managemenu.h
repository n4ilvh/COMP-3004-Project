#ifndef MANAGEMENU_H
#define MANAGEMENU_H

#include "featurepage.h"

class QTreeWidget;
class QPushButton;
class ManagerControl;

class ManageMenu : public FeaturePage
{
    Q_OBJECT
public:
    enum class Mode { ViewOnly, Editable };
    explicit ManageMenu(ManagerControl &control, Mode mode = Mode::Editable, QWidget *parent = nullptr);
    void refresh() override;

private slots:
    void onSelectionChanged();
    void onChangePrice();

private:
    QTreeWidget *m_tree;
    QPushButton *m_changePrice;
    ManagerControl &m_control;
    Mode m_mode;
};

#endif // MANAGEMENU_H
