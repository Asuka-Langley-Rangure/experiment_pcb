#pragma once

#include <QColor>
#include <QJsonObject>
#include <QPointF>
#include <QRectF>

enum class GraphicShapeType { Line, Rectangle, Circle };

class GraphicShape {
public:
    GraphicShape() = default;
    GraphicShape(GraphicShapeType type,
                 const QPointF& start,
                 const QPointF& end,
                 double lineWidth = 0.15,
                 const QColor& color = Qt::white);

    GraphicShapeType type() const;
    void setType(GraphicShapeType type);

    QPointF start() const;
    void setStart(const QPointF& start);

    QPointF end() const;
    void setEnd(const QPointF& end);

    QRectF rect() const;
    void setRect(const QRectF& rect);

    double lineWidth() const;
    void setLineWidth(double width);

    QColor color() const;
    void setColor(const QColor& color);

    QJsonObject toJson() const;
    static GraphicShape fromJson(const QJsonObject& obj);

private:
    GraphicShapeType m_type{GraphicShapeType::Line};
    QPointF m_start{0.0, 0.0};
    QPointF m_end{1.0, 0.0};
    QRectF m_rect{QPointF(-0.5, -0.5), QSizeF(1.0, 1.0)};
    double m_lineWidth{0.15};
    QColor m_color{Qt::white};
};

