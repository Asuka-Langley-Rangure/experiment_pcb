#pragma once

#include <QColor>
#include <QJsonObject>
#include <QRectF>
#include <QString>

class CopperPour {
public:
    CopperPour() = default;
    CopperPour(const QRectF& area, QString layer = QStringLiteral("Top"), double clearance = 0.3);

    QRectF area() const;
    void setArea(const QRectF& rect);

    QString layer() const;
    void setLayer(const QString& layer);

    double clearance() const;
    void setClearance(double clearance);

    bool hatched() const;
    void setHatched(bool hatched);

    QJsonObject toJson() const;
    static CopperPour fromJson(const QJsonObject& obj);

private:
    QRectF m_area;
    QString m_layer{QStringLiteral("Top")};
    double m_clearance{0.3};
    bool m_hatched{false};
};
