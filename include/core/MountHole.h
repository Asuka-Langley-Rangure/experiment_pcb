#pragma once

#include <QJsonObject>
#include <QPointF>
#include <QString>

class MountHole {
public:
    MountHole() = default;
    MountHole(const QPointF& position,
              double drill,
              double clearance = 0.3,
              bool plated = false,
              double annularRing = 0.0,
              QString note = {});

    QPointF position() const;
    void setPosition(const QPointF& pos);

    double drill() const;
    void setDrill(double drill);

    double clearance() const;
    void setClearance(double clearance);

    bool plated() const;
    void setPlated(bool plated);

    double annularRing() const;
    void setAnnularRing(double ring);

    QString note() const;
    void setNote(const QString& note);

    QJsonObject toJson() const;
    static MountHole fromJson(const QJsonObject& obj);

private:
    QPointF m_position{0.0, 0.0};
    double m_drill{2.0};
    double m_clearance{0.3};
    bool m_plated{false};
    double m_annularRing{0.0};
    QString m_note;
};


