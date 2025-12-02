#include "core/LayerGroup.h"

#include <QJsonArray>

LayerGroup::LayerGroup(QString name, QStringList layers, bool visible)
    : m_name(std::move(name))
    , m_layers(std::move(layers))
    , m_visible(visible) {}

const QString& LayerGroup::name() const { return m_name; }
void LayerGroup::setName(const QString& name) { m_name = name; }

QStringList LayerGroup::layers() const { return m_layers; }
void LayerGroup::setLayers(const QStringList& layers) { m_layers = layers; }

bool LayerGroup::isVisible() const { return m_visible; }
void LayerGroup::setVisible(bool visible) { m_visible = visible; }

QJsonObject LayerGroup::toJson() const {
    return {
        {"name", m_name},
        {"layers", QJsonArray::fromStringList(m_layers)},
        {"visible", m_visible}
    };
}

LayerGroup LayerGroup::fromJson(const QJsonObject& obj) {
    LayerGroup group;
    group.m_name = obj["name"].toString(QStringLiteral("Layer"));
    QStringList layers;
    const auto arr = obj["layers"].toArray();
    for (const auto& entry : arr) {
        layers << entry.toString();
    }
    if (!layers.isEmpty()) {
        group.m_layers = layers;
    }
    group.m_visible = obj["visible"].toBool(true);
    return group;
}

QVector<LayerGroup> LayerGroup::defaultGroups() {
    return {
        LayerGroup(QStringLiteral("Top"), {QStringLiteral("Top"), QStringLiteral("TopSilk")}, true),
        LayerGroup(QStringLiteral("Bottom"), {QStringLiteral("Bottom"), QStringLiteral("BottomSilk")}, true),
        LayerGroup(QStringLiteral("Mechanical"), {QStringLiteral("Mechanical")}, true)
    };
}
