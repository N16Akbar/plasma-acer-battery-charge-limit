#pragma once

#include <KAuth/ActionReply>
#include <QObject>
#include <QVariantMap>

class BatteryHealthHelper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    KAuth::ActionReply set(const QVariantMap &arguments);
};
