#pragma once

#include <QColor>
#include <QJsonObject>
#include <QLineF>

class SilkLine {
public:
    SilkLine() = default;
    SilkLine(const QPointF& start, const QPointF& end, double width, const QColor& color);

    QLineF line() const;
    void setLine(const QLineF& line);

    double width() const;
    void setWidth(double width);

    QColor color() const;
    void setColor(const QColor& color);

    QJsonObject toJson() const;
    static SilkLine fromJson(const QJsonObject& obj);

private:
    QLineF m_line;
    double m_width{0.15};
    QColor m_color{Qt::white};
};




