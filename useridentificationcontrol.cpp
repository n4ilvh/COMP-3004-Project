#include "useridentificationcontrol.h"
#include "systemdata.h"
#include "database.h"
#include <QSqlQuery>
#include <QVariant>

User *UserIdentificationControl::identify(const QString &identifier) const
{
    const QString key = identifier.trimmed();
    if (key.isEmpty()) return nullptr;
    QSqlQuery query(Database::connection());
    query.prepare("SELECT u.username FROM user u "
                  "LEFT JOIN customer c ON c.user_id = u.user_id "
                  "LEFT JOIN staff s ON s.user_id = u.user_id "
                  "WHERE u.username = :username COLLATE NOCASE "
                  "OR c.loyalty_number = :loyalty COLLATE NOCASE "
                  "OR s.staff_id = :staff COLLATE NOCASE");
    query.bindValue(":username", key);
    query.bindValue(":loyalty", key);
    query.bindValue(":staff", key);
    if (!query.exec() || !query.next()) return nullptr;
    const QString username = query.value(0).toString();
    if (query.next()) return nullptr;
    // Reuse the existing domain object so other features share its state.
    for (const auto &user : m_data.users()) {
        if (user->username() == username) return user.get();
    }
    return nullptr;
}
