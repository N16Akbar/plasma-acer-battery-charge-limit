#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

class BatteryHealth : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool available READ available NOTIFY stateChanged)
    Q_PROPERTY(bool enabled READ enabled NOTIFY stateChanged)

public:
    explicit BatteryHealth(QObject *parent = nullptr);

    bool available() const;
    bool enabled() const;

    Q_INVOKABLE void setEnabled(bool enabled);

Q_SIGNALS:
    void stateChanged();

private:
    void refresh();

    bool m_available = false;
    bool m_enabled = false;
};
