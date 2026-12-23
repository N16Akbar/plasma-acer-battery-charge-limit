#pragma once

#include <KAuth/ActionReply>
#include <QObject>
#include <QVariantMap>

class BatteryControlsHelper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    KAuth::ActionReply sethealth(const QVariantMap &arguments);
    KAuth::ActionReply setcalibration(const QVariantMap &arguments);
    KAuth::ActionReply restorehealth(const QVariantMap &arguments);
};
