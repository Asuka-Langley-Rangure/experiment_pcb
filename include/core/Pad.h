#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QSizeF>
#include <QString>

enum class PadShape { Rect, Circle, Oval };

class Pad {
public:
    Pad() = default;
    Pad(int number,
        PadShape shape,
        const QSizeF& size,
        double drill,
        const QPointF& position,
        double clearance = 0.2,
        double maskExpansion = 0.05,
        bool plated = true,
        QString layer = QStringLiteral("Top"));

    int number() const;
    void setNumber(int number);

    QPointF position() const;
    void setPosition(const QPointF& pos);

    QSizeF size() const;
    void setSize(const QSizeF& size);

    double drill() const;
    void setDrill(double drill);

    PadShape shape() const;
    void setShape(PadShape shape);

    double clearance() const;
    void setClearance(double clearance);

    double maskExpansion() const;
    void setMaskExpansion(double expansion);

    bool plated() const;
    void setPlated(bool plated);

    QString layer() const;
    void setLayer(const QString& layer);

    QJsonObject toJson() const;
    static Pad fromJson(const QJsonObject& obj);

private:
    int m_number{0};
    PadShape m_shape{PadShape::Rect};
    QSizeF m_size{QSizeF(1.0, 1.5)};
    double m_drill{0.3};
    QPointF m_position{0.0, 0.0};
    double m_clearance{0.2};
    double m_maskExpansion{0.05};
    bool m_plated{true};
    QString m_layer{QStringLiteral("Top")};
};



