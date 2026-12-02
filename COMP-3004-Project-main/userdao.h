#ifndef USERDAO_H
#define USERDAO_H

#include <QString>

class SystemData;

namespace UserDao{
bool loadUsers(SystemData &data);
QString lastError();
}

#endif // USERDAO_H
