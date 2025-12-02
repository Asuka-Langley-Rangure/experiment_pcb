#include "core/CopperPour.h"

CopperPour::CopperPour(const QRectF& area, QString layer, double clearance)
    : m_area(area)
    , m_layer(std::move(layer))
    , m_clearance(clearance) {}

QRectF CopperPour::area() const { return m_area; }
void CopperPour::setArea(const QRectF& rect) { m_area = rect; }

QString CopperPour::layer() const { return m_layer; }
void CopperPour::setLayer(const QString& layer) { m_layer = layer; }

double CopperPour::clearance() const { return m_clearance; }
void CopperPour::setClearance(double clearance) { m_clearance = clearance; }

bool CopperPour::hatched() const { return m_hatched; }
void CopperPour::setHatched(bool hatched) { m_hatched = hatched; }

QJsonObject CopperPour::toJson() const {
    return {
        {"x", m_area.x()},
        {"y", m_area.y()},
        {"w", m_area.width()},
        {"h", m_area.height()},
        {"layer", m_layer},
        {"clearance", m_clearance},
        {"hatched", m_hatched}
    };
}

CopperPour CopperPour::fromJson(const QJsonObject& obj) {
    CopperPour pour;
    pour.m_area = QRectF(obj["x"].toDouble(),
                         obj["y"].toDouble(),
                         obj["w"].toDouble(10.0),
                         obj["h"].toDouble(10.0));
    pour.m_layer = obj["layer"].toString(QStringLiteral("Top"));
    pour.m_clearance = obj["clearance"].toDouble(0.3);
    pour.m_hatched = obj["hatched"].toBool(false);
    return pour;
}
