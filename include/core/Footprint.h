#pragma once

#include "core/ComponentInstance.h"
#include "core/CopperPour.h"
#include "core/GraphicShape.h"
#include "core/LayerGroup.h"
#include "core/MountHole.h"
#include "core/NetConnection.h"
#include "core/Pad.h"
#include "core/Pin.h"
#include "core/SilkLine.h"
#include "core/TextLabel.h"

#include <QJsonObject>
#include <QRectF>
#include <QString>
#include <QVector>

class Footprint {
public:
    Footprint() = default;
    explicit Footprint(QString name);

    const QString& name() const;
    void setName(const QString& name);

    QString description() const;
    void setDescription(const QString& description);

    double pitch() const;
    void setPitch(double pitch);

    QVector<Pad>& pads();
    const QVector<Pad>& pads() const;

    QVector<Pin>& pins();
    const QVector<Pin>& pins() const;

    QVector<SilkLine>& silks();
    const QVector<SilkLine>& silks() const;

    QVector<TextLabel>& texts();
    const QVector<TextLabel>& texts() const;

    QVector<MountHole>& holes();
    const QVector<MountHole>& holes() const;

    QVector<GraphicShape>& shapes();
    const QVector<GraphicShape>& shapes() const;

    QVector<ComponentInstance>& components();
    const QVector<ComponentInstance>& components() const;

    QVector<NetConnection>& nets();
    const QVector<NetConnection>& nets() const;

    QVector<CopperPour>& pours();
    const QVector<CopperPour>& pours() const;

    QVector<LayerGroup>& layerGroups();
    const QVector<LayerGroup>& layerGroups() const;

    void addPad(const Pad& pad);
    void addPin(const Pin& pin);
    void addSilk(const SilkLine& silk);
    void addText(const TextLabel& text);
    void addHole(const MountHole& hole);
    void addShape(const GraphicShape& shape);
    void addComponent(const ComponentInstance& component);
    void addNet(const NetConnection& net);
    void addCopperPour(const CopperPour& pour);
    void setLayerGroups(const QVector<LayerGroup>& groups);

    QRectF boundingRect() const;

    QJsonObject toJson() const;
    static Footprint fromJson(const QJsonObject& obj, QString* error = nullptr);

private:
    QString m_name{"Unnamed"};
    QString m_description;
    double m_pitch{2.54};
    QVector<Pad> m_pads;
    QVector<Pin> m_pins;
    QVector<SilkLine> m_silks;
    QVector<TextLabel> m_texts;
    QVector<MountHole> m_holes;
    QVector<GraphicShape> m_shapes;
    QVector<ComponentInstance> m_components;
    QVector<NetConnection> m_nets;
    QVector<CopperPour> m_pours;
    QVector<LayerGroup> m_layerGroups;
};


