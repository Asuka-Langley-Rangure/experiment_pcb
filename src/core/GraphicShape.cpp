#include "core/GraphicShape.h"

#include <QJsonArray>

namespace {
QString typeToString(GraphicShapeType type) {
    switch (type) {
    case GraphicShapeType::Line: return "line";
    case GraphicShapeType::Rectangle: return "rect";
    case GraphicShapeType::Circle: return "circle";
    }
    return "line";
}

GraphicShapeType typeFromString(const QString& value) {
    if (value == "rect") return GraphicShapeType::Rectangle;
    if (value == "circle") return GraphicShapeType::Circle;
    return GraphicShapeType::Line;
}
}

GraphicShape::GraphicShape(GraphicShapeType type,
                           const QPointF& start,
                           const QPointF& end,
                           double lineWidth,
                           const QColor& color)
    : m_type(type)
    , m_start(start)
    , m_end(end)
    , m_rect(QRectF(start, end).normalized())
    , m_lineWidth(lineWidth)
    , m_color(color) {}

GraphicShapeType GraphicShape::type() const { return m_type; }
void GraphicShape::setType(GraphicShapeType type) { m_type = type; }

QPointF GraphicShape::start() const { return m_start; }
void GraphicShape::setStart(const QPointF& start) { m_start = start; m_rect = QRectF(start, m_end).normalized(); }

QPointF GraphicShape::end() const { return m_end; }
void GraphicShape::setEnd(const QPointF& end) { m_end = end; m_rect = QRectF(m_start, end).normalized(); }

QRectF GraphicShape::rect() const { return m_rect; }
void GraphicShape::setRect(const QRectF& rect) { m_rect = rect.normalized(); }

double GraphicShape::lineWidth() const { return m_lineWidth; }
void GraphicShape::setLineWidth(double width) { m_lineWidth = width; }

QColor GraphicShape::color() const { return m_color; }
void GraphicShape::setColor(const QColor& color) { m_color = color; }

QJsonObject GraphicShape::toJson() const {
    QJsonObject obj{
        {"type", typeToString(m_type)},
        {"lineWidth", m_lineWidth},
        {"color", m_color.name(QColor::HexRgb)}
    };
    obj["start"] = QJsonArray{m_start.x(), m_start.y()};
    obj["end"] = QJsonArray{m_end.x(), m_end.y()};
    obj["rect"] = QJsonArray{m_rect.topLeft().x(), m_rect.topLeft().y(),
                             m_rect.width(), m_rect.height()};
    return obj;
}

GraphicShape GraphicShape::fromJson(const QJsonObject& obj) {
    GraphicShape shape;
    shape.m_type = typeFromString(obj["type"].toString("line"));
    const auto start = obj["start"].toArray();
    if (start.size() == 2) {
        shape.m_start = QPointF(start[0].toDouble(), start[1].toDouble());
    }
    const auto end = obj["end"].toArray();
    if (end.size() == 2) {
        shape.m_end = QPointF(end[0].toDouble(), end[1].toDouble());
    }
    const auto rect = obj["rect"].toArray();
    if (rect.size() == 4) {
        shape.m_rect = QRectF(QPointF(rect[0].toDouble(), rect[1].toDouble()),
                              QSizeF(rect[2].toDouble(), rect[3].toDouble())).normalized();
    }
    shape.m_lineWidth = obj["lineWidth"].toDouble(0.15);
    shape.m_color = QColor(obj["color"].toString("#ffffff"));
    return shape;
}

