#include "userdao.h"
#include "database.h"
#include "systemdata.h"
#include "customer.h"
#include "staff.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
QString g_lastError;
}

namespace UserDao{
bool loadUsers(SystemData &data){
    QSqlQuery query(Database::connection());
    query.prepare(
                "SELECT u.user_id, u.username, u.name, u.type, "
                        "       c.loyalty_number, c.email, c.home_address, "
                        "       c.loyalty_points, c.account_credit_cents, s.staff_id "
                        "FROM user u "
                        "LEFT JOIN customer c ON c.user_id = u.user_id "
                        "LEFT JOIN staff s ON s.user_id = u.user_id "
                        "ORDER BY u.user_id;");

    if (!query.exec()){
        g_lastError = query.lastError().text();
        return false;
    }

    while (query.next()){
        const QString name = query.value(2).toString();
        const QString username = query.value(1).toString();
        const QString type = query.value(3).toString();

        if (type == "Customer"){
            data.addUser(std::make_unique<Customer>(
                             name, username,
                             query.value(4).toString(),
                             query.value(5).toString(),
                             query.value(6).toString(),
                             query.value(7).toInt(),
                             query.value(8).toInt()/100.0));
        }else{
            const QString staffId = query.value(9).toString();
            if(type == "Kitchen")
                data.addUser(std::make_unique<Kitchen>(name, username, staffId));
            else if(type == "Cashier")
                data.addUser(std::make_unique<Cashier>(name, username, staffId));
            else if(type == "Manager")
                data.addUser(std::make_unique<Manager>(name, username, staffId));
            else if(type == "Admin")
                data.addUser(std::make_unique<Admin>(name, username, staffId));
            else {
                g_lastError = "Unkown user type in database: " + type;
                return false;
            }
        }
    }
    return true;
}
QString lastError() {return g_lastError;}
}
