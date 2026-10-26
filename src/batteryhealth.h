#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

class BatteryHealth : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool available READ available NOTIFY stateChanged)
    Q_PROPERTY(bool enabled READ enabled NOTIFY stateChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY stateChanged)

public:
    explicit BatteryHealth(QObject *parent = nullptr);

    bool available() const;
    bool enabled() const;
    bool busy() const;
    QString errorMessage() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setEnabled(bool enabled);

Q_SIGNALS:
    void stateChanged();

private:
    bool m_available = false;
    bool m_enabled = false;
    bool m_busy = false;
    QString m_errorMessage;
};
