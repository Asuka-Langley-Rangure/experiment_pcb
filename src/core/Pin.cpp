#include "core/Pin.h"

#include <QJsonArray>
#include <utility>

namespace {
QString shapeToString(PinShape shape) {
    switch (shape) {
    case PinShape::Round: return "round";
    case PinShape::Square: return "square";
    }
    return "round";
}

PinShape shapeFromString(const QString& value) {
    if (value == "square") return PinShape::Square;
    return PinShape::Round;
}
}

Pin::Pin(int number,
         PinShape shape,
         const QPointF& position,
         double diameter,
         bool throughHole,
         double clearance,
         double maskExpansion,
         QString layer)
    : m_number(number)
    , m_shape(shape)
    , m_position(position)
    , m_diameter(diameter)
    , m_throughHole(throughHole)
    , m_clearance(clearance)
    , m_maskExpansion(maskExpansion)
    , m_layer(std::move(layer)) {}

int Pin::number() const { return m_number; }
void Pin::setNumber(int number) { m_number = number; }

QPointF Pin::position() const { return m_position; }
void Pin::setPosition(const QPointF& pos) { m_position = pos; }

PinShape Pin::shape() const { return m_shape; }
void Pin::setShape(PinShape shape) { m_shape = shape; }

double Pin::diameter() const { return m_diameter; }
void Pin::setDiameter(double diameter) { m_diameter = diameter; }

bool Pin::throughHole() const { return m_throughHole; }
void Pin::setThroughHole(bool through) { m_throughHole = through; }

double Pin::clearance() const { return m_clearance; }
void Pin::setClearance(double clearance) { m_clearance = clearance; }

double Pin::maskExpansion() const { return m_maskExpansion; }
void Pin::setMaskExpansion(double expansion) { m_maskExpansion = expansion; }

QString Pin::function() const { return m_function; }
void Pin::setFunction(const QString& function) { m_function = function; }

QString Pin::layer() const { return m_layer; }
void Pin::setLayer(const QString& layer) { m_layer = layer; }

QJsonObject Pin::toJson() const {
    return {
        {"number", m_number},
        {"shape", shapeToString(m_shape)},
        {"position", QJsonArray{m_position.x(), m_position.y()}},
        {"diameter", m_diameter},
        {"throughHole", m_throughHole},
        {"clearance", m_clearance},
        {"maskExpansion", m_maskExpansion},
        {"function", m_function},
        {"layer", m_layer}
    };
}

Pin Pin::fromJson(const QJsonObject& obj) {
    Pin pin;
    pin.m_number = obj["number"].toInt();
    pin.m_shape = shapeFromString(obj["shape"].toString());
    const auto pos = obj["position"].toArray();
    pin.m_position = QPointF(pos[0].toDouble(), pos[1].toDouble());
    pin.m_diameter = obj["diameter"].toDouble(0.8);
    pin.m_throughHole = obj["throughHole"].toBool(true);
    pin.m_clearance = obj["clearance"].toDouble(0.2);
    pin.m_maskExpansion = obj["maskExpansion"].toDouble(0.05);
    pin.m_function = obj["function"].toString();
    pin.m_layer = obj["layer"].toString(QStringLiteral("Top"));
    return pin;
}



