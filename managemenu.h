#ifndef MANAGEMENU_H
#define MANAGEMENU_H

#include "featurepage.h"

class QTreeWidget;

class ManageMenu : public FeaturePage
{
public:
    explicit ManageMenu(QWidget *parent = nullptr);
    void refresh() override;

private:
    QTreeWidget *m_tree;
};

#endif // MANAGEMENU_H
