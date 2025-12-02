#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QString>

enum class PinShape { Round, Square };

class Pin {
public:
    Pin() = default;
    Pin(int number,
        PinShape shape,
        const QPointF& position,
        double diameter = 0.8,
        bool throughHole = true,
        double clearance = 0.2,
        double maskExpansion = 0.05,
        QString layer = QStringLiteral("Top"));

    int number() const;
    void setNumber(int number);

    QPointF position() const;
    void setPosition(const QPointF& pos);

    PinShape shape() const;
    void setShape(PinShape shape);

    double diameter() const;
    void setDiameter(double diameter);

    bool throughHole() const;
    void setThroughHole(bool through);

    double clearance() const;
    void setClearance(double clearance);

    double maskExpansion() const;
    void setMaskExpansion(double expansion);

    QString function() const;
    void setFunction(const QString& function);

    QString layer() const;
    void setLayer(const QString& layer);

    QJsonObject toJson() const;
    static Pin fromJson(const QJsonObject& obj);

private:
    int m_number{0};
    PinShape m_shape{PinShape::Round};
    QPointF m_position{0.0, 0.0};
    double m_diameter{0.8};
    bool m_throughHole{true};
    double m_clearance{0.2};
    double m_maskExpansion{0.05};
    QString m_function;
    QString m_layer{QStringLiteral("Top")};
};



