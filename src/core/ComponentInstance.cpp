#include "core/ComponentInstance.h"

#include "core/Footprint.h"
#include "core/Pad.h"
#include "core/Pin.h"

#include <QJsonArray>
#include <QtMath>

QString ComponentInstance::reference() const { return m_reference; }
void ComponentInstance::setReference(const QString& reference) { m_reference = reference; }

QString ComponentInstance::footprintName() const { return m_footprintName; }
void ComponentInstance::setFootprintName(const QString& name) { m_footprintName = name; }

QString ComponentInstance::displayName() const { return m_displayName.isEmpty() ? m_reference : m_displayName; }
void ComponentInstance::setDisplayName(const QString& text) { m_displayName = text; }

QPointF ComponentInstance::position() const { return m_position; }
void ComponentInstance::setPosition(const QPointF& pos) { m_position = pos; }

double ComponentInstance::rotation() const { return m_rotation; }
void ComponentInstance::setRotation(double degrees) { m_rotation = degrees; }

QString ComponentInstance::layer() const { return m_layer; }
void ComponentInstance::setLayer(const QString& layer) { m_layer = layer; }

QSizeF ComponentInstance::size() const { return m_size; }
void ComponentInstance::setSize(const QSizeF& size) { m_size = size; }

QRectF ComponentInstance::boundingRect() const {
    return QRectF(QPointF(-m_size.width() / 2.0, -m_size.height() / 2.0), m_size)
        .translated(m_position);
}

QVector<ComponentPin>& ComponentInstance::pins() { return m_pins; }
const QVector<ComponentPin>& ComponentInstance::pins() const { return m_pins; }
void ComponentInstance::setPins(const QVector<ComponentPin>& pins) { m_pins = pins; }

static QPointF rotatePoint(const QPointF& point, double degrees) {
    const double radians = qDegreesToRadians(degrees);
    const double s = qSin(radians);
    const double c = qCos(radians);
    return QPointF(point.x() * c - point.y() * s, point.x() * s + point.y() * c);
}

QPointF ComponentInstance::pinScenePosition(int number) const {
    for (const auto& pin : m_pins) {
        if (pin.number == number) {
            return m_position + rotatePoint(pin.localPosition, m_rotation);
        }
    }
    return m_position;
}

QJsonObject ComponentInstance::toJson() const {
    QJsonArray pins;
    for (const auto& pin : m_pins) {
        QJsonObject obj{
            {"number", pin.number},
            {"name", pin.name},
            {"x", pin.localPosition.x()},
            {"y", pin.localPosition.y()}
        };
        pins.append(obj);
    }
    return {
        {"reference", m_reference},
        {"footprintName", m_footprintName},
        {"displayName", m_displayName},
        {"position", QJsonObject{{"x", m_position.x()}, {"y", m_position.y()}}},
        {"rotation", m_rotation},
        {"layer", m_layer},
        {"size", QJsonObject{{"w", m_size.width()}, {"h", m_size.height()}}},
        {"pins", pins}
    };
}

ComponentInstance ComponentInstance::fromJson(const QJsonObject& obj) {
    ComponentInstance instance;
    instance.m_reference = obj["reference"].toString(QStringLiteral("U1"));
    instance.m_footprintName = obj["footprintName"].toString();
    instance.m_displayName = obj["displayName"].toString();
    const auto pos = obj["position"].toObject();
    instance.m_position = QPointF(pos["x"].toDouble(), pos["y"].toDouble());
    instance.m_rotation = obj["rotation"].toDouble(0.0);
    instance.m_layer = obj["layer"].toString(QStringLiteral("Top"));
    const auto size = obj["size"].toObject();
    instance.m_size = QSizeF(size["w"].toDouble(5.0), size["h"].toDouble(5.0));
    const auto pins = obj["pins"].toArray();
    QVector<ComponentPin> pinList;
    pinList.reserve(pins.size());
    for (const auto& entry : pins) {
        ComponentPin pin;
        const auto pinObj = entry.toObject();
        pin.number = pinObj["number"].toInt();
        pin.name = pinObj["name"].toString();
        pin.localPosition = QPointF(pinObj["x"].toDouble(), pinObj["y"].toDouble());
        pinList.push_back(pin);
    }
    instance.m_pins = pinList;
    return instance;
}

ComponentInstance ComponentInstance::fromFootprint(const Footprint& footprint,
                                                   const QString& reference,
                                                   const QString& layer) {
    ComponentInstance instance;
    instance.m_reference = reference;
    instance.m_footprintName = footprint.name();
    instance.m_displayName = footprint.description();
    instance.m_layer = layer;
    QRectF rect = footprint.boundingRect();
    if (rect.isNull() || !rect.isValid()) {
        rect = QRectF(QPointF(-5, -5), QSizeF(10, 10));
    }
    instance.m_size = rect.size();
    instance.m_position = rect.center();
    QVector<ComponentPin> pinList;
    for (const auto& pad : footprint.pads()) {
        ComponentPin pin;
        pin.number = pad.number();
        pin.name = QStringLiteral("Pad%1").arg(pad.number());
        pin.localPosition = pad.position() - rect.center();
        pinList.push_back(pin);
    }
    for (const auto& pinData : footprint.pins()) {
        ComponentPin cp;
        cp.number = pinData.number();
        cp.name = QStringLiteral("Pin%1").arg(pinData.number());
        cp.localPosition = pinData.position() - rect.center();
        pinList.push_back(cp);
    }
    instance.m_pins = pinList;
    instance.m_position = QPointF(0, 0);
    return instance;
}
