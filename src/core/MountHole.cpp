#include "core/MountHole.h"

#include <QJsonArray>
#include <utility>

MountHole::MountHole(const QPointF& position,
                     double drill,
                     double clearance,
                     bool plated,
                     double annularRing,
                     QString note)
    : m_position(position)
    , m_drill(drill)
    , m_clearance(clearance)
    , m_plated(plated)
    , m_annularRing(annularRing)
    , m_note(std::move(note)) {}

QPointF MountHole::position() const { return m_position; }
void MountHole::setPosition(const QPointF& pos) { m_position = pos; }

double MountHole::drill() const { return m_drill; }
void MountHole::setDrill(double drill) { m_drill = drill; }

double MountHole::clearance() const { return m_clearance; }
void MountHole::setClearance(double clearance) { m_clearance = clearance; }

bool MountHole::plated() const { return m_plated; }
void MountHole::setPlated(bool plated) { m_plated = plated; }

double MountHole::annularRing() const { return m_annularRing; }
void MountHole::setAnnularRing(double ring) { m_annularRing = ring; }

QString MountHole::note() const { return m_note; }
void MountHole::setNote(const QString& note) { m_note = note; }

QJsonObject MountHole::toJson() const {
    return {
        {"position", QJsonArray{m_position.x(), m_position.y()}},
        {"drill", m_drill},
        {"clearance", m_clearance},
        {"plated", m_plated},
        {"annularRing", m_annularRing},
        {"note", m_note}
    };
}

MountHole MountHole::fromJson(const QJsonObject& obj) {
    const auto pos = obj["position"].toArray();
    MountHole hole(
        QPointF(pos[0].toDouble(), pos[1].toDouble()),
        obj["drill"].toDouble(2.0),
        obj["clearance"].toDouble(0.3),
        obj["plated"].toBool(false),
        obj["annularRing"].toDouble(0.0),
        obj["note"].toString());
    return hole;
}


