#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QRectF>
#include <QSizeF>
#include <QString>
#include <QVector>

class Footprint;

struct ComponentPin {
    int number{0};
    QString name;
    QPointF localPosition;
};

class ComponentInstance {
public:
    ComponentInstance() = default;

    QString reference() const;
    void setReference(const QString& reference);

    QString footprintName() const;
    void setFootprintName(const QString& name);

    QString displayName() const;
    void setDisplayName(const QString& text);

    QPointF position() const;
    void setPosition(const QPointF& pos);

    double rotation() const;
    void setRotation(double degrees);

    QString layer() const;
    void setLayer(const QString& layer);

    QSizeF size() const;
    void setSize(const QSizeF& size);

    QRectF boundingRect() const;

    QVector<ComponentPin>& pins();
    const QVector<ComponentPin>& pins() const;
    void setPins(const QVector<ComponentPin>& pins);

    QPointF pinScenePosition(int number) const;

    QJsonObject toJson() const;
    static ComponentInstance fromJson(const QJsonObject& obj);
    static ComponentInstance fromFootprint(const Footprint& footprint,
                                           const QString& reference,
                                           const QString& layer = QStringLiteral("Top"));

private:
    QString m_reference{"U1"};
    QString m_footprintName;
    QString m_displayName;
    QPointF m_position{0.0, 0.0};
    double m_rotation{0.0};
    QString m_layer{QStringLiteral("Top")};
    QSizeF m_size{5.0, 5.0};
    QVector<ComponentPin> m_pins;
};
