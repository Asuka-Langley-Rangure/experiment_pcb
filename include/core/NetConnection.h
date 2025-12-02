#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QString>
#include <QVector>

struct NetPinRef {
    QString reference;
    int pinNumber{0};
};

class NetConnection {
public:
    NetConnection() = default;
    explicit NetConnection(QString name);

    QString name() const;
    void setName(const QString& name);

    QVector<NetPinRef>& pins();
    const QVector<NetPinRef>& pins() const;

    QVector<QPointF>& waypoints();
    const QVector<QPointF>& waypoints() const;

    QJsonObject toJson() const;
    static NetConnection fromJson(const QJsonObject& obj);

private:
    QString m_name;
    QVector<NetPinRef> m_pins;
    QVector<QPointF> m_waypoints;
};
