#pragma once

#include <QGraphicsView>
#include <QVariantMap>

#include "core/CommandStack.h"
#include "core/Footprint.h"

class CanvasWidget : public QGraphicsView {
    Q_OBJECT
public:
    enum class Tool { Select, Pad, Pin, Silk, Text, Hole, LineShape, RectShape, CircleShape };

    explicit CanvasWidget(QWidget* parent = nullptr);

    void setFootprint(const Footprint& fp);
    Footprint footprint() const;

    void setTool(Tool tool);
    void setCommandStack(CommandStack* stack);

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
    QVector<QVariantMap> selectedElements() const;
    void restoreSelection();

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
};
