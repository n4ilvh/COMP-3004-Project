#ifndef USERIDENTIFICATIONCONTROL_H
#define USERIDENTIFICATIONCONTROL_H

#include <QString>

class SystemData;
class User;

// Control class: verifies a username or ID against SQLite.
// (User identification only - not true authentication.)
class UserIdentificationControl {
public:
    explicit UserIdentificationControl(const SystemData &data) : m_data(data) {}
    User *identify(const QString &identifier) const;

private:
    const SystemData &m_data;
};

#endif // USERIDENTIFICATIONCONTROL_H
