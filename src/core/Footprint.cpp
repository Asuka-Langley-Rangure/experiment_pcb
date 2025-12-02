#include "core/Footprint.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QObject>

Footprint::Footprint(QString name)
    : m_name(std::move(name)) {
    m_layerGroups = LayerGroup::defaultGroups();
}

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

QVector<ComponentInstance>& Footprint::components() { return m_components; }
const QVector<ComponentInstance>& Footprint::components() const { return m_components; }

QVector<NetConnection>& Footprint::nets() { return m_nets; }
const QVector<NetConnection>& Footprint::nets() const { return m_nets; }

QVector<CopperPour>& Footprint::pours() { return m_pours; }
const QVector<CopperPour>& Footprint::pours() const { return m_pours; }

QVector<LayerGroup>& Footprint::layerGroups() { return m_layerGroups; }
const QVector<LayerGroup>& Footprint::layerGroups() const { return m_layerGroups; }

void Footprint::addPad(const Pad& pad) { m_pads.push_back(pad); }
void Footprint::addPin(const Pin& pin) { m_pins.push_back(pin); }
void Footprint::addSilk(const SilkLine& silk) { m_silks.push_back(silk); }
void Footprint::addText(const TextLabel& text) { m_texts.push_back(text); }
void Footprint::addHole(const MountHole& hole) { m_holes.push_back(hole); }
void Footprint::addShape(const GraphicShape& shape) { m_shapes.push_back(shape); }
void Footprint::addComponent(const ComponentInstance& component) { m_components.push_back(component); }
void Footprint::addNet(const NetConnection& net) { m_nets.push_back(net); }
void Footprint::addCopperPour(const CopperPour& pour) { m_pours.push_back(pour); }
void Footprint::setLayerGroups(const QVector<LayerGroup>& groups) { m_layerGroups = groups; }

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

    QJsonArray components;
    for (const auto& component : m_components) components.append(component.toJson());

    QJsonArray nets;
    for (const auto& net : m_nets) nets.append(net.toJson());

    QJsonArray pours;
    for (const auto& pour : m_pours) pours.append(pour.toJson());

    QJsonArray layerGroups;
    for (const auto& group : m_layerGroups) layerGroups.append(group.toJson());

    return {
        {"name", m_name},
        {"description", m_description},
        {"pitch", m_pitch},
        {"pads", pads},
        {"pins", pins},
        {"silks", silks},
        {"texts", texts},
        {"holes", holes},
        {"shapes", shapes},
        {"components", components},
        {"nets", nets},
        {"pours", pours},
        {"layerGroups", layerGroups}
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

    const auto components = obj["components"].toArray();
    for (const auto& component : components) {
        fp.m_components.push_back(ComponentInstance::fromJson(component.toObject()));
    }

    const auto nets = obj["nets"].toArray();
    for (const auto& net : nets) {
        fp.m_nets.push_back(NetConnection::fromJson(net.toObject()));
    }

    const auto pours = obj["pours"].toArray();
    for (const auto& pour : pours) {
        fp.m_pours.push_back(CopperPour::fromJson(pour.toObject()));
    }

    const auto groups = obj["layerGroups"].toArray();
    if (!groups.isEmpty()) {
        fp.m_layerGroups.clear();
        for (const auto& group : groups) {
            fp.m_layerGroups.push_back(LayerGroup::fromJson(group.toObject()));
        }
    } else {
        fp.m_layerGroups = LayerGroup::defaultGroups();
    }

    if (fp.m_pads.isEmpty() && fp.m_pins.isEmpty()) {
        if (error) *error = QObject::tr("Footprint must contain pads or pins.");
    }

    return fp;
}
