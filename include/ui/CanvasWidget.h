#pragma once

#include <QGraphicsView>
#include <QHash>
#include <QSet>
#include <QVariantMap>
#include <optional>

#include "core/CommandStack.h"
#include "core/Footprint.h"

class CanvasWidget : public QGraphicsView {
    Q_OBJECT
public:
    enum class Tool {
        Select,
        Pad,
        Pin,
        Silk,
        Text,
        Hole,
        LineShape,
        RectShape,
        CircleShape,
        PlaceComponent,
        Wire,
        CopperPour
    };

    explicit CanvasWidget(QWidget* parent = nullptr);

    void setFootprint(const Footprint& fp);
    Footprint footprint() const;

    void setTool(Tool tool);
    void setCommandStack(CommandStack* stack);
    void setComponentPrototype(const Footprint& fp);
    void setVisibleLayers(const QStringList& layers);
    void setActiveLayer(const QString& layer);
    void autoArrangeSelectedComponents();

signals:
    void footprintChanged(const Footprint& fp);
    void cursorPositionChanged(const QPointF& scenePos);
    void elementSelected(const QVariantMap& payload);

protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void drawForeground(QPainter* painter, const QRectF& rect) override;

private:
    void rebuildScene();
    QPointF snapToGrid(const QPointF& pos) const;
    QPointF mapToSceneSnap(const QPoint& pos) const;
    void updateStatusFromCursor(const QPoint& pos);
    void handleSelectionChanged();
    void deleteSelection();
    void drawSelectionOverlay(QPainter* painter);
    void drawShapePreview(QPainter* painter);
    void drawCopperPreview(QPainter* painter);
    void drawRoutingPreview(QPainter* painter);
    QVector<QVariantMap> selectedElements() const;
    void restoreSelection();
    void rebuildLayerFilter();
    void commitFootprintChange(const Footprint& before);
    QString nextReferenceFor(const QString& footprintName);
    QString nextNetName();
    QPointF componentPinPosition(const ComponentInstance& component, int pinNumber) const;
    std::optional<NetPinRef> hitTestPin(const QPointF& pos) const;
    const ComponentInstance* componentByReference(const QString& ref) const;
    int componentIndex(const QString& ref) const;
    void rebuildReferenceCounters();
    bool isLayerVisible(const QString& layer) const;
    void ensureNetCounterFromExisting();

    Footprint m_fp;
    Tool m_tool{Tool::Select};
    CommandStack* m_stack{nullptr};
    bool m_isPanning{false};
    QPoint m_lastPanPos;
    QVector<QVariantMap> m_lastSelection;
    bool m_blockSelectionSignals{false};
    bool m_isDrawingShape{false};
    Tool m_activeShapeTool{Tool::LineShape};
    QPointF m_drawStart{0.0, 0.0};
    QPointF m_drawCurrent{0.0, 0.0};
    bool m_isDrawingCopper{false};
    QPointF m_copperStart{0.0, 0.0};
    QPointF m_copperCurrent{0.0, 0.0};
    bool m_hasComponentPrototype{false};
    Footprint m_componentPrototype;
    QStringList m_visibleLayers;
    QString m_activeLayer{QStringLiteral("Top")};
    bool m_filterLayers{false};
    QSet<QString> m_visibleLayerSet;
    bool m_isRouting{false};
    std::optional<NetPinRef> m_routeStartPin;
    QPointF m_routePreview;
    int m_netCounter{1};
    QHash<QString, int> m_referenceCount;
};
