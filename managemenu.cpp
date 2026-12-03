#include "managemenu.h"
#include "database.h"

#include <QFont>
#include <QHash>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>
#include <QTreeWidget>
#include <QVariant>
#include <QVBoxLayout>

ManageMenu::ManageMenu(QWidget *parent) : FeaturePage ("Manage Menu", parent)
{
    //set up the menu table
    m_tree = new QTreeWidget(this);
    m_tree->setColumnCount(3);
    m_tree->setHeaderLabels(QStringList{"Item", "Price", "Quantity"});
    m_tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_tree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    contentLayout()->addWidget(m_tree);
}

void ManageMenu::refresh()
{
    //Clearing the table
    m_tree->clear();

    //Connecting to the database and grabbing the relevant information
    QSqlQuery query(Database::connection());
    if(!query.exec("SELECT m.item_id, m.name, m.category, m.price_cents, i.display_name, i.unit, mi.quantity "
                   "From menu_item m "
                   "LEFT JOIN menu_item_ingredient mi ON mi.item_id = m.item_id "
                   "LEFT JOIN ingredient i ON i.ingredient_id = mi.ingredient_id "
                   "ORDER BY m.category, m.name, i.display_name")) {
        QMessageBox::warning(this, "Manage Menu", "Could not read the menu:\n" + query.lastError().text());

        return;
    }

    QHash<QString, QTreeWidgetItem *> categories;
    QHash<int, QTreeWidgetItem *> items;

    while (query.next()){
        const int itemId = query.value(0).toInt();
        const QString category = query.value(2).toString();

        QTreeWidgetItem *&categoryRow = categories[category];
        if (!categoryRow){
            categoryRow = new QTreeWidgetItem(m_tree, QStringList{category});
            categoryRow -> setFirstColumnSpanned(true);
            QFont bold = categoryRow->font(0);
            bold.setBold(true);
            categoryRow->setFont(0,bold);
            categoryRow->setExpanded(true);
        }

        QTreeWidgetItem *&itemRow = items[itemId];
        if (!itemRow) {
            itemRow = new QTreeWidgetItem(categoryRow);
            itemRow->setText(0, query.value(1).toString());
            itemRow->setText(1, QString("$%1").arg(query.value(3).toInt() / 100.0, 0, 'f', 2));
            itemRow->setData(0, Qt::UserRole, itemId);
        }

        if (!query.value(4).isNull()){
            auto *ingredientRow = new QTreeWidgetItem(itemRow);
            ingredientRow -> setText(0, query.value(4).toString());
            ingredientRow->setText(2, QString("%1 %2")
                                   .arg(query.value(6).toInt())
                                   .arg(query.value(5).toString()));
        }
    }
}
