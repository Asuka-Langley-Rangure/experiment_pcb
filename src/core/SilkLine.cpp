#include "core/SilkLine.h"

#include <QJsonArray>

SilkLine::SilkLine(const QPointF& start, const QPointF& end, double width, const QColor& color)
    : m_line(start, end)
    , m_width(width)
    , m_color(color) {}

QLineF SilkLine::line() const { return m_line; }
void SilkLine::setLine(const QLineF& line) { m_line = line; }

double SilkLine::width() const { return m_width; }
void SilkLine::setWidth(double width) { m_width = width; }

QColor SilkLine::color() const { return m_color; }
void SilkLine::setColor(const QColor& color) { m_color = color; }

QJsonObject SilkLine::toJson() const {
    return {
        {"start", QJsonArray{m_line.x1(), m_line.y1()}},
        {"end", QJsonArray{m_line.x2(), m_line.y2()}},
        {"width", m_width},
        {"color", m_color.name(QColor::HexRgb)}
    };
}

SilkLine SilkLine::fromJson(const QJsonObject& obj) {
    const auto start = obj["start"].toArray();
    const auto end = obj["end"].toArray();
    SilkLine silk({start[0].toDouble(), start[1].toDouble()},
                  {end[0].toDouble(), end[1].toDouble()},
                  obj["width"].toDouble(),
                  QColor(obj["color"].toString("#ffffff")));
    return silk;
}




