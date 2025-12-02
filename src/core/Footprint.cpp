#include "core/Footprint.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QObject>

Footprint::Footprint(QString name)
    : m_name(std::move(name)) {}

const QString& Footprint::name() const { return m_name; }
void Footprint::setName(const QString& name) { m_name = name; }

QString Footprint::description() const { return m_description; }
void Footprint::setDescription(const QString& description) { m_description = description; }

double Footprint::pitch() const { return m_pitch; }
void Footprint::setPitch(double pitch) { m_pitch = pitch; }

QVector<Pad>& Footprint::pads() { return m_pads; }
const QVector<Pad>& Footprint::pads() const { return m_pads; }

QVector<Pin>& Footprint::pins() { return m_pins; }
const QVector<Pin>& Footprint::pins() const { return m_pins; }

QVector<SilkLine>& Footprint::silks() { return m_silks; }
const QVector<SilkLine>& Footprint::silks() const { return m_silks; }

QVector<TextLabel>& Footprint::texts() { return m_texts; }
const QVector<TextLabel>& Footprint::texts() const { return m_texts; }

QVector<MountHole>& Footprint::holes() { return m_holes; }
const QVector<MountHole>& Footprint::holes() const { return m_holes; }

QVector<GraphicShape>& Footprint::shapes() { return m_shapes; }
const QVector<GraphicShape>& Footprint::shapes() const { return m_shapes; }

void Footprint::addPad(const Pad& pad) { m_pads.push_back(pad); }
void Footprint::addPin(const Pin& pin) { m_pins.push_back(pin); }
void Footprint::addSilk(const SilkLine& silk) { m_silks.push_back(silk); }
void Footprint::addText(const TextLabel& text) { m_texts.push_back(text); }
void Footprint::addHole(const MountHole& hole) { m_holes.push_back(hole); }
void Footprint::addShape(const GraphicShape& shape) { m_shapes.push_back(shape); }

QRectF Footprint::boundingRect() const {
    QRectF rect;
    auto accumulate = [&](const QPointF& pos) {
        if (rect.isNull()) rect = QRectF(pos, QSizeF(0, 0));
        rect |= QRectF(pos, QSizeF(0, 0));
    };
    for (const auto& pad : m_pads) {
        accumulate(pad.position());
    }
    for (const auto& pin : m_pins) {
        accumulate(pin.position());
    }
    for (const auto& silk : m_silks) {
        accumulate(silk.line().p1());
        accumulate(silk.line().p2());
    }
    for (const auto& text : m_texts) {
        accumulate(text.position());
    }
    for (const auto& hole : m_holes) {
        accumulate(hole.position());
    }
    for (const auto& shape : m_shapes) {
        accumulate(shape.start());
        accumulate(shape.end());
        accumulate(shape.rect().center());
    }
    return rect.normalized().adjusted(-5, -5, 5, 5);
}

QJsonObject Footprint::toJson() const {
    auto pads = QJsonArray();
    for (const auto& pad : m_pads) pads.append(pad.toJson());

    auto pins = QJsonArray();
    for (const auto& pin : m_pins) pins.append(pin.toJson());

    auto silks = QJsonArray();
    for (const auto& silk : m_silks) silks.append(silk.toJson());

    auto texts = QJsonArray();
    for (const auto& text : m_texts) texts.append(text.toJson());

    auto holes = QJsonArray();
    for (const auto& hole : m_holes) holes.append(hole.toJson());

    auto shapes = QJsonArray();
    for (const auto& shape : m_shapes) shapes.append(shape.toJson());

    return {
        {"name", m_name},
        {"description", m_description},
        {"pitch", m_pitch},
        {"pads", pads},
        {"pins", pins},
        {"silks", silks},
        {"texts", texts},
        {"holes", holes},
        {"shapes", shapes}
    };
}

Footprint Footprint::fromJson(const QJsonObject& obj, QString* error) {
    Footprint fp(obj["name"].toString("Unnamed"));
    fp.m_description = obj["description"].toString();
    fp.m_pitch = obj["pitch"].toDouble(2.54);

    const auto pads = obj["pads"].toArray();
    for (const auto& pad : pads) {
        fp.m_pads.push_back(Pad::fromJson(pad.toObject()));
    }
    const auto pins = obj["pins"].toArray();
    for (const auto& pin : pins) {
        fp.m_pins.push_back(Pin::fromJson(pin.toObject()));
    }
    const auto silks = obj["silks"].toArray();
    for (const auto& silk : silks) {
        fp.m_silks.push_back(SilkLine::fromJson(silk.toObject()));
    }
    const auto texts = obj["texts"].toArray();
    for (const auto& text : texts) {
        fp.m_texts.push_back(TextLabel::fromJson(text.toObject()));
    }
    const auto holes = obj["holes"].toArray();
    for (const auto& hole : holes) {
        fp.m_holes.push_back(MountHole::fromJson(hole.toObject()));
    }
    const auto shapes = obj["shapes"].toArray();
    for (const auto& shape : shapes) {
        fp.m_shapes.push_back(GraphicShape::fromJson(shape.toObject()));
    }

    if (fp.m_pads.isEmpty() && fp.m_pins.isEmpty()) {
        if (error) *error = QObject::tr("Footprint must contain pads or pins.");
    }

    return fp;
}

