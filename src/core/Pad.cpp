#include "core/Pad.h"

#include <QJsonArray>
#include <utility>

namespace {
QString shapeToString(PadShape shape) {
    switch (shape) {
    case PadShape::Rect: return "rect";
    case PadShape::Circle: return "circle";
    case PadShape::Oval: return "oval";
    }
    return "rect";
}

PadShape shapeFromString(const QString& value) {
    if (value == "circle") return PadShape::Circle;
    if (value == "oval") return PadShape::Oval;
    return PadShape::Rect;
}
}

Pad::Pad(int number,
         PadShape shape,
         const QSizeF& size,
         double drill,
         const QPointF& position,
         double clearance,
         double maskExpansion,
         bool plated,
         QString layer)
    : m_number(number)
    , m_shape(shape)
    , m_size(size)
    , m_drill(drill)
    , m_position(position)
    , m_clearance(clearance)
    , m_maskExpansion(maskExpansion)
    , m_plated(plated)
    , m_layer(std::move(layer)) {}

int Pad::number() const { return m_number; }
void Pad::setNumber(int number) { m_number = number; }

QPointF Pad::position() const { return m_position; }
void Pad::setPosition(const QPointF& pos) { m_position = pos; }

QSizeF Pad::size() const { return m_size; }
void Pad::setSize(const QSizeF& size) { m_size = size; }

double Pad::drill() const { return m_drill; }
void Pad::setDrill(double drill) { m_drill = drill; }

PadShape Pad::shape() const { return m_shape; }
void Pad::setShape(PadShape shape) { m_shape = shape; }

double Pad::clearance() const { return m_clearance; }
void Pad::setClearance(double clearance) { m_clearance = clearance; }

double Pad::maskExpansion() const { return m_maskExpansion; }
void Pad::setMaskExpansion(double expansion) { m_maskExpansion = expansion; }

bool Pad::plated() const { return m_plated; }
void Pad::setPlated(bool plated) { m_plated = plated; }

QString Pad::layer() const { return m_layer; }
void Pad::setLayer(const QString& layer) { m_layer = layer; }

QJsonObject Pad::toJson() const {
    return {
        {"number", m_number},
        {"shape", shapeToString(m_shape)},
        {"size", QJsonArray{m_size.width(), m_size.height()}},
        {"drill", m_drill},
        {"position", QJsonArray{m_position.x(), m_position.y()}},
        {"clearance", m_clearance},
        {"maskExpansion", m_maskExpansion},
        {"plated", m_plated},
        {"layer", m_layer}
    };
}

Pad Pad::fromJson(const QJsonObject& obj) {
    Pad pad;
    pad.m_number = obj["number"].toInt();
    pad.m_shape = shapeFromString(obj["shape"].toString());
    const auto size = obj["size"].toArray();
    pad.m_size = QSizeF(size[0].toDouble(), size[1].toDouble());
    pad.m_drill = obj["drill"].toDouble();
    const auto pos = obj["position"].toArray();
    pad.m_position = QPointF(pos[0].toDouble(), pos[1].toDouble());
    pad.m_clearance = obj["clearance"].toDouble(0.2);
    pad.m_maskExpansion = obj["maskExpansion"].toDouble(0.05);
    pad.m_plated = obj["plated"].toBool(true);
    pad.m_layer = obj["layer"].toString(QStringLiteral("Top"));
    return pad;
}



