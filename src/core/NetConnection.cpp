#include "core/NetConnection.h"

#include <QJsonArray>

NetConnection::NetConnection(QString name)
    : m_name(std::move(name)) {}

QString NetConnection::name() const { return m_name; }
void NetConnection::setName(const QString& name) { m_name = name; }

QVector<NetPinRef>& NetConnection::pins() { return m_pins; }
const QVector<NetPinRef>& NetConnection::pins() const { return m_pins; }

QVector<QPointF>& NetConnection::waypoints() { return m_waypoints; }
const QVector<QPointF>& NetConnection::waypoints() const { return m_waypoints; }

QJsonObject NetConnection::toJson() const {
    QJsonArray pinArray;
    for (const auto& ref : m_pins) {
        pinArray.append(QJsonObject{
            {"reference", ref.reference},
            {"pin", ref.pinNumber}
        });
    }
    QJsonArray points;
    for (const auto& pt : m_waypoints) {
        points.append(QJsonObject{{"x", pt.x()}, {"y", pt.y()}});
    }
    return {
        {"name", m_name},
        {"pins", pinArray},
        {"points", points}
    };
}

NetConnection NetConnection::fromJson(const QJsonObject& obj) {
    NetConnection net(obj["name"].toString());
    QVector<NetPinRef> pins;
    const auto arr = obj["pins"].toArray();
    for (const auto& entry : arr) {
        NetPinRef ref;
        const auto refObj = entry.toObject();
        ref.reference = refObj["reference"].toString();
        ref.pinNumber = refObj["pin"].toInt();
        pins.push_back(ref);
    }
    net.m_pins = pins;
    QVector<QPointF> pts;
    const auto pointArr = obj["points"].toArray();
    for (const auto& entry : pointArr) {
        const auto ptObj = entry.toObject();
        pts.push_back(QPointF(ptObj["x"].toDouble(), ptObj["y"].toDouble()));
    }
    net.m_waypoints = pts;
    return net;
}
