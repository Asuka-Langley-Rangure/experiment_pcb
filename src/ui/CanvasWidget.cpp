#include "ui/CanvasWidget.h"

#include "ui/DrawingEngine.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsPathItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QHash>
#include <QLineF>
#include <QMouseEvent>
#include <QPainter>
#include <QScrollBar>
#include <QWheelEvent>
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
constexpr double kGridStep = 0.5;
constexpr int kDataTypeRole = 0;
constexpr int kDataIndexRole = 1;
constexpr int kShapeTypeRole = 2;
constexpr double kShapeLineWidth = 0.15;
constexpr double kMinShapeDragDistance = 1e-3;
constexpr double kPinHitRadius = 0.75;
constexpr double kComponentSpacing = 6.0;

bool isShapeTool(CanvasWidget::Tool tool) {
    return tool == CanvasWidget::Tool::LineShape ||
           tool == CanvasWidget::Tool::RectShape ||
           tool == CanvasWidget::Tool::CircleShape;
}

QRectF normalizedRect(const QPointF& start, const QPointF& end) {
    QRectF rect(start, end);
    return rect.normalized();
}

bool hasMeaningfulDrag(const QPointF& start, const QPointF& end) {
    return QLineF(start, end).length() >= kMinShapeDragDistance;
}

QString defaultReferencePrefix(const QString& footprintName) {
    for (const auto& ch : footprintName) {
        if (ch.isLetter()) {
            return QString(ch).toUpper();
        }
    }
    return QStringLiteral("U");
}

GraphicShape createShapeFromDrag(CanvasWidget::Tool tool,
                                 const QPointF& start,
                                 const QPointF& end) {
    switch (tool) {
    case CanvasWidget::Tool::LineShape:
        return GraphicShape(GraphicShapeType::Line, start, end, kShapeLineWidth, Qt::white);
    case CanvasWidget::Tool::RectShape: {
        QRectF rect = normalizedRect(start, end);
        GraphicShape shape(GraphicShapeType::Rectangle,
                           rect.topLeft(),
                           rect.bottomRight(),
                           kShapeLineWidth,
                           QColor("#0bd0ff"));
        shape.setRect(rect);
        return shape;
    }
    case CanvasWidget::Tool::CircleShape: {
        QRectF rect = normalizedRect(start, end);
        GraphicShape shape(GraphicShapeType::Circle,
                           rect.topLeft(),
                           rect.bottomRight(),
                           kShapeLineWidth,
                           QColor("#ffbf00"));
        shape.setRect(rect);
        return shape;
    }
    default:
        break;
    }
    return {};
}
}

CanvasWidget::CanvasWidget(QWidget* parent)
    : QGraphicsView(parent) {
    setScene(new QGraphicsScene(this));
    scene()->setSceneRect(-100, -100, 200, 200);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::RubberBandDrag);
    setViewportUpdateMode(FullViewportUpdate);
    setMouseTracking(true);

    connect(scene(), &QGraphicsScene::selectionChanged, this, &CanvasWidget::handleSelectionChanged);
}

void CanvasWidget::setFootprint(const Footprint& fp) {
    auto previousSelection = m_lastSelection;
    m_blockSelectionSignals = true;
    m_fp = fp;
    rebuildReferenceCounters();
    rebuildLayerFilter();
    ensureNetCounterFromExisting();
    rebuildScene();
    m_blockSelectionSignals = false;
    m_lastSelection = previousSelection;
    restoreSelection();
}

Footprint CanvasWidget::footprint() const {
    return m_fp;
}

void CanvasWidget::setTool(Tool tool) {
    if (m_isDrawingShape && tool != m_activeShapeTool) {
        m_isDrawingShape = false;
        viewport()->update();
    }
    if (tool != Tool::Wire && m_isRouting) {
        m_isRouting = false;
        m_routeStartPin.reset();
        viewport()->update();
    }
    if (tool != Tool::CopperPour && m_isDrawingCopper) {
        m_isDrawingCopper = false;
        viewport()->update();
    }
    m_tool = tool;
}

void CanvasWidget::setCommandStack(CommandStack* stack) {
    m_stack = stack;
}

void CanvasWidget::setComponentPrototype(const Footprint& fp) {
    m_componentPrototype = fp;
    m_hasComponentPrototype = true;
}

void CanvasWidget::setVisibleLayers(const QStringList& layers) {
    m_visibleLayers = layers;
    m_visibleLayerSet = QSet<QString>(layers.begin(), layers.end());
    m_filterLayers = !layers.isEmpty();
    rebuildScene();
}

void CanvasWidget::setActiveLayer(const QString& layer) {
    if (layer.isEmpty()) return;
    m_activeLayer = layer;
}

void CanvasWidget::autoArrangeSelectedComponents() {
    QVector<int> selectedIndices;
    for (auto* item : scene()->selectedItems()) {
        if (item->data(kDataTypeRole).toString() == "component") {
            selectedIndices.push_back(item->data(kDataIndexRole).toInt());
        }
    }
    if (selectedIndices.size() < 2) return;

    Footprint before = m_fp;
    auto nets = m_fp.nets();
    auto& components = m_fp.components();

    auto connectivityScore = [&](int idx) {
        const QString ref = components.at(idx).reference();
        int score = 0;
        for (const auto& net : nets) {
            for (const auto& pin : net.pins()) {
                if (pin.reference == ref) {
                    score++;
                }
            }
        }
        return score;
    };

    std::sort(selectedIndices.begin(), selectedIndices.end(), [&](int a, int b) {
        return connectivityScore(a) > connectivityScore(b);
    });

    QPointF centroid(0, 0);
    for (int idx : selectedIndices) {
        centroid += components.at(idx).position();
    }
    centroid /= selectedIndices.size();

    double cursorX = centroid.x();
    double baseY = centroid.y();
    for (int idx : selectedIndices) {
        auto& comp = components[idx];
        comp.setPosition(QPointF(cursorX, baseY));
        cursorX += comp.size().width() + kComponentSpacing;
    }

    commitFootprintChange(before);
}
void CanvasWidget::wheelEvent(QWheelEvent* event) {
    constexpr double scaleFactor = 1.15;
    if (event->angleDelta().y() > 0) {
        scale(scaleFactor, scaleFactor);
    } else {
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);
    }
    event->accept();
}

void CanvasWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton) {
        m_isPanning = true;
        m_lastPanPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        auto scenePos = mapToSceneSnap(event->pos());

        if (isShapeTool(m_tool)) {
            m_isDrawingShape = true;
            m_activeShapeTool = m_tool;
            m_drawStart = scenePos;
            m_drawCurrent = scenePos;
            viewport()->update();
            event->accept();
            return;
        }

        if (m_tool == Tool::CopperPour) {
            m_isDrawingCopper = true;
            m_copperStart = scenePos;
            m_copperCurrent = scenePos;
            viewport()->update();
            event->accept();
            return;
        }

        if (m_tool == Tool::PlaceComponent && m_hasComponentPrototype) {
            Footprint before = m_fp;
            ComponentInstance instance = ComponentInstance::fromFootprint(
                m_componentPrototype,
                nextReferenceFor(m_componentPrototype.name()),
                m_activeLayer);
            instance.setPosition(scenePos);
            m_fp.addComponent(instance);
            commitFootprintChange(before);
            event->accept();
            return;
        }

        if (m_tool == Tool::Wire) {
            auto pin = hitTestPin(scenePos);
            if (pin.has_value()) {
                m_isRouting = true;
                m_routeStartPin = pin;
                m_routePreview = scenePos;
                viewport()->update();
            }
            event->accept();
            return;
        }

        if (m_tool == Tool::Select) {
            QGraphicsView::mousePressEvent(event);
            return;
        }

        Footprint before = m_fp;
        switch (m_tool) {
        case Tool::Pad: {
            Pad pad(before.pads().size() + 1, PadShape::Rect, QSizeF(1.5, 2.0), 0.8, scenePos);
            m_fp.addPad(pad);
            break;
        }
        case Tool::Pin: {
            Pin pin(before.pins().size() + 1, PinShape::Round, scenePos);
            m_fp.addPin(pin);
            break;
        }
        case Tool::Silk: {
            SilkLine silk(scenePos - QPointF(1, 0), scenePos + QPointF(1, 0), 0.15, Qt::white);
            m_fp.addSilk(silk);
            break;
        }
        case Tool::Text: {
            TextLabel text("TXT", scenePos, 1.0, "Helvetica");
            m_fp.addText(text);
            break;
        }
        case Tool::Hole: {
            MountHole hole(scenePos, 2.5);
            m_fp.addHole(hole);
            break;
        }
        case Tool::Select:
            break;
        }

        auto after = m_fp;
        if (m_stack) {
            m_stack->push({
                [this, after]() {
                    m_fp = after;
                    rebuildScene();
                    emit footprintChanged(m_fp);
                },
                [this, before]() {
                    m_fp = before;
                    rebuildScene();
                    emit footprintChanged(m_fp);
                }
            });
        } else {
            rebuildScene();
            emit footprintChanged(m_fp);
        }
        event->accept();
        return;
    }

    QGraphicsView::mousePressEvent(event);
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event) {
    if (m_isPanning) {
        QPoint delta = event->pos() - m_lastPanPos;
        m_lastPanPos = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        event->accept();
        return;
    }

    if (m_isDrawingShape) {
        m_drawCurrent = mapToSceneSnap(event->pos());
        updateStatusFromCursor(event->pos());
        viewport()->update();
        event->accept();
        return;
    }

    if (m_isDrawingCopper) {
        m_copperCurrent = mapToSceneSnap(event->pos());
        updateStatusFromCursor(event->pos());
        viewport()->update();
        event->accept();
        return;
    }

    if (m_isRouting) {
        m_routePreview = mapToSceneSnap(event->pos());
        updateStatusFromCursor(event->pos());
        viewport()->update();
        event->accept();
        return;
    }

    updateStatusFromCursor(event->pos());
    QGraphicsView::mouseMoveEvent(event);
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton && m_isPanning) {
        m_isPanning = false;
        unsetCursor();
        event->accept();
        return;
    }

    if (m_isDrawingShape) {
        if (event->button() == Qt::RightButton) {
            m_isDrawingShape = false;
            viewport()->update();
            event->accept();
            return;
        }
        if (event->button() == Qt::LeftButton) {
            m_drawCurrent = mapToSceneSnap(event->pos());
            QPointF start = m_drawStart;
            QPointF end = m_drawCurrent;
            m_isDrawingShape = false;
            viewport()->update();
            if (!hasMeaningfulDrag(start, end) || !isShapeTool(m_activeShapeTool)) {
                event->accept();
                return;
            }
            Footprint before = m_fp;
            GraphicShape shape = createShapeFromDrag(m_activeShapeTool, start, end);
            m_fp.addShape(shape);
            auto after = m_fp;
            if (m_stack) {
                m_stack->push({
                    [this, after]() {
                        m_fp = after;
                        rebuildScene();
                        emit footprintChanged(m_fp);
                    },
                    [this, before]() {
                        m_fp = before;
                        rebuildScene();
                        emit footprintChanged(m_fp);
                    }
                });
            } else {
                rebuildScene();
                emit footprintChanged(m_fp);
            }
            event->accept();
            return;
        }
    }

    if (m_isDrawingCopper) {
        if (event->button() == Qt::RightButton) {
            m_isDrawingCopper = false;
            viewport()->update();
            event->accept();
            return;
        }
        if (event->button() == Qt::LeftButton) {
            m_copperCurrent = mapToSceneSnap(event->pos());
            QRectF rect = normalizedRect(m_copperStart, m_copperCurrent);
            m_isDrawingCopper = false;
            viewport()->update();
            if (!rect.isValid() || rect.width() < kMinShapeDragDistance || rect.height() < kMinShapeDragDistance) {
                event->accept();
                return;
            }
            Footprint before = m_fp;
            CopperPour pour(rect, m_activeLayer, 0.3);
            m_fp.addCopperPour(pour);
            commitFootprintChange(before);
            event->accept();
            return;
        }
    }

    if (m_isRouting) {
        if (event->button() == Qt::RightButton) {
            m_isRouting = false;
            m_routeStartPin.reset();
            viewport()->update();
            event->accept();
            return;
        }
        if (event->button() == Qt::LeftButton) {
            auto endPin = hitTestPin(mapToSceneSnap(event->pos()));
            if (m_routeStartPin && endPin && !(m_routeStartPin->reference == endPin->reference && m_routeStartPin->pinNumber == endPin->pinNumber)) {
                Footprint before = m_fp;
                NetConnection net(nextNetName());
                net.pins().push_back(*m_routeStartPin);
                net.pins().push_back(*endPin);
                if (const auto* compStart = componentByReference(m_routeStartPin->reference)) {
                    net.waypoints().push_back(componentPinPosition(*compStart, m_routeStartPin->pinNumber));
                }
                if (const auto* compEnd = componentByReference(endPin->reference)) {
                    net.waypoints().push_back(componentPinPosition(*compEnd, endPin->pinNumber));
                }
                m_fp.addNet(net);
                commitFootprintChange(before);
            }
            m_isRouting = false;
            m_routeStartPin.reset();
            viewport()->update();
            event->accept();
            return;
        }
    }

    if (event->button() == Qt::LeftButton && m_tool == Tool::Select) {
        Footprint before = m_fp;
        bool changed = false;
        for (auto* item : scene()->items()) {
            if (!item->data(kDataTypeRole).isValid()) continue;
            QString type = item->data(kDataTypeRole).toString();
            int index = item->data(kDataIndexRole).toInt();
            if (type == "pad" && index >= 0 && index < m_fp.pads().size()) {
                auto pos = item->pos();
                if (m_fp.pads()[index].position() != pos) {
                    m_fp.pads()[index].setPosition(pos);
                    changed = true;
                }
            } else if (type == "pin" && index < m_fp.pins().size()) {
                auto pos = item->pos();
                if (m_fp.pins()[index].position() != pos) {
                    m_fp.pins()[index].setPosition(pos);
                    changed = true;
                }
            } else if (type == "text" && index < m_fp.texts().size()) {
                auto pos = item->pos();
                if (m_fp.texts()[index].position() != pos) {
                    m_fp.texts()[index].setPosition(pos);
                    changed = true;
                }
            } else if (type == "silk" && index < m_fp.silks().size()) {
                auto line = qgraphicsitem_cast<QGraphicsLineItem*>(item);
                if (!line) continue;
                const auto l = line->line();
                const auto pos = line->pos();
                QLineF newLine(l.x1() + pos.x(), l.y1() + pos.y(),
                               l.x2() + pos.x(), l.y2() + pos.y());
                auto current = m_fp.silks()[index].line();
                if (current != newLine) {
                    m_fp.silks()[index].setLine(newLine);
                    changed = true;
                }
            } else if (type == "hole" && index < m_fp.holes().size()) {
                auto pos = item->pos();
                if (m_fp.holes()[index].position() != pos) {
                    m_fp.holes()[index].setPosition(pos);
                    changed = true;
                }
            } else if (type == "component" && index < m_fp.components().size()) {
                auto pos = item->pos();
                if (m_fp.components()[index].position() != pos) {
                    m_fp.components()[index].setPosition(pos);
                    changed = true;
                }
            }
        }
        if (changed) {
            commitFootprintChange(before);
        }
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void CanvasWidget::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Delete) {
        deleteSelection();
        event->accept();
        return;
    }
    QGraphicsView::keyPressEvent(event);
}

void CanvasWidget::rebuildScene() {
    scene()->clear();

    int idx = 0;
    for (const auto& pad : m_fp.pads()) {
        if (!isLayerVisible(pad.layer())) continue;
        auto rect = QRectF(-pad.size().width() / 2, -pad.size().height() / 2,
                           pad.size().width(), pad.size().height());
        auto item = scene()->addRect(rect, QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
        item->setPos(pad.position());
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "pad");
        item->setData(kDataIndexRole, idx++);
    }
    idx = 0;
    for (const auto& pin : m_fp.pins()) {
        if (!isLayerVisible(pin.layer())) continue;
        auto item = scene()->addEllipse(-0.5, -0.5, 1.0, 1.0, QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
        item->setPos(pin.position());
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "pin");
        item->setData(kDataIndexRole, idx++);
    }
    idx = 0;
    for (const auto& silk : m_fp.silks()) {
        auto item = scene()->addLine(silk.line(), QPen(Qt::transparent, silk.width() + 0.2));
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "silk");
        item->setData(kDataIndexRole, idx++);
    }
    idx = 0;
    for (const auto& text : m_fp.texts()) {
        auto item = scene()->addEllipse(-0.5, -0.5, 1.0, 1.0,
                                        QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
        item->setPos(text.position());
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "text");
        item->setData(kDataIndexRole, idx++);
    }
    idx = 0;
    for (const auto& hole : m_fp.holes()) {
        const double radius = hole.drill() / 2.0;
        auto item = scene()->addEllipse(-radius, -radius, radius * 2, radius * 2,
                                        QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
        item->setPos(hole.position());
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "hole");
        item->setData(kDataIndexRole, idx++);
    }
    idx = 0;
    for (const auto& shape : m_fp.shapes()) {
        QGraphicsItem* item = nullptr;
        switch (shape.type()) {
        case GraphicShapeType::Line:
            item = scene()->addLine(QLineF(shape.start(), shape.end()),
                                    QPen(Qt::transparent, shape.lineWidth() + 0.2));
            break;
        case GraphicShapeType::Rectangle:
            item = scene()->addRect(shape.rect(), QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
            break;
        case GraphicShapeType::Circle:
            item = scene()->addEllipse(shape.rect(), QPen(Qt::transparent, 0.5), QBrush(Qt::NoBrush));
            break;
        }
        if (!item) continue;
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setData(kDataTypeRole, "shape");
        item->setData(kDataIndexRole, idx++);
        item->setData(kShapeTypeRole, static_cast<int>(shape.type()));
    }

    idx = 0;
    for (const auto& component : m_fp.components()) {
        if (!isLayerVisible(component.layer())) continue;
        QRectF rect(QPointF(-component.size().width() / 2.0, -component.size().height() / 2.0), component.size());
        auto item = scene()->addRect(rect, QPen(QColor("#0bd0ff"), 0.2), QBrush(Qt::NoBrush));
        item->setPos(component.position());
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        item->setFlag(QGraphicsItem::ItemIsMovable);
        item->setData(kDataTypeRole, "component");
        item->setData(kDataIndexRole, idx);
        auto label = new QGraphicsSimpleTextItem(component.reference(), item);
        label->setBrush(Qt::white);
        label->setPos(-component.size().width() / 2.0, -component.size().height() / 2.0 - 1.0);
        ++idx;
    }

    idx = 0;
    for (const auto& net : m_fp.nets()) {
        QVector<QPointF> nodes;
        for (const auto& ref : net.pins()) {
            if (const auto* comp = componentByReference(ref.reference)) {
                nodes.push_back(componentPinPosition(*comp, ref.pinNumber));
            }
        }
        if (nodes.size() < 2) {
            ++idx;
            continue;
        }
        for (int i = 1; i < nodes.size(); ++i) {
            auto item = scene()->addLine(QLineF(nodes[i - 1], nodes[i]), QPen(QColor("#38ff5e"), 0.25));
            item->setData(kDataTypeRole, "net");
            item->setData(kDataIndexRole, idx);
        }
        ++idx;
    }

    idx = 0;
    for (const auto& pour : m_fp.pours()) {
        if (!isLayerVisible(pour.layer())) continue;
        auto item = scene()->addRect(pour.area(), QPen(QColor("#ffaa00"), 0.15, Qt::DashLine), QBrush(Qt::NoBrush));
        item->setData(kDataTypeRole, "copper");
        item->setData(kDataIndexRole, idx++);
        item->setFlag(QGraphicsItem::ItemIsSelectable);
    }
}

QPointF CanvasWidget::snapToGrid(const QPointF& pos) const {
    auto snap = [](double value) {
        return std::round(value / kGridStep) * kGridStep;
    };
    return QPointF(snap(pos.x()), snap(pos.y()));
}

QPointF CanvasWidget::mapToSceneSnap(const QPoint& pos) const {
    return snapToGrid(mapToScene(pos));
}

void CanvasWidget::updateStatusFromCursor(const QPoint& pos) {
    emit cursorPositionChanged(mapToSceneSnap(pos));
}

void CanvasWidget::handleSelectionChanged() {
    if (m_blockSelectionSignals) return;
    if (scene()->selectedItems().isEmpty()) {
        m_lastSelection.clear();
        emit elementSelected({});
        return;
    }
    m_lastSelection = selectedElements();
    emit elementSelected(m_lastSelection.first());
}

void CanvasWidget::drawBackground(QPainter* painter, const QRectF& rect) {
    painter->fillRect(rect, QColor(20, 20, 20));

    const double step = kGridStep;
    const double left = std::floor(rect.left() / step) * step;
    const double top = std::floor(rect.top() / step) * step;

    QPen fine(QColor(40, 40, 40), 0);
    painter->setPen(fine);
    for (double x = left; x < rect.right(); x += step) {
        painter->drawLine(QLineF(x, rect.top(), x, rect.bottom()));
    }
    for (double y = top; y < rect.bottom(); y += step) {
        painter->drawLine(QLineF(rect.left(), y, rect.right(), y));
    }

    QPen axisPen(QColor(70, 70, 70), 0);
    painter->setPen(axisPen);
    painter->drawLine(QLineF(0, rect.top(), 0, rect.bottom()));
    painter->drawLine(QLineF(rect.left(), 0, rect.right(), 0));
}

void CanvasWidget::drawForeground(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(rect);
    DrawingEngine::drawFootprint(painter, m_fp);
    drawShapePreview(painter);
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(255, 170, 0, 40));
    for (const auto& pour : m_fp.pours()) {
        if (!isLayerVisible(pour.layer())) continue;
        painter->drawRect(pour.area());
    }
    painter->restore();
    drawCopperPreview(painter);
    drawRoutingPreview(painter);
    drawSelectionOverlay(painter);
}

void CanvasWidget::drawShapePreview(QPainter* painter) {
    if (!m_isDrawingShape || !isShapeTool(m_activeShapeTool)) return;

    painter->save();
    QPen pen(Qt::white, 0);
    pen.setStyle(Qt::DashLine);
    switch (m_activeShapeTool) {
    case Tool::LineShape:
        pen.setColor(Qt::white);
        break;
    case Tool::RectShape:
        pen.setColor(QColor("#0bd0ff"));
        break;
    case Tool::CircleShape:
        pen.setColor(QColor("#ffbf00"));
        break;
    default:
        break;
    }
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    switch (m_activeShapeTool) {
    case Tool::LineShape:
        painter->drawLine(QLineF(m_drawStart, m_drawCurrent));
        break;
    case Tool::RectShape:
        painter->drawRect(normalizedRect(m_drawStart, m_drawCurrent));
        break;
    case Tool::CircleShape:
        painter->drawEllipse(normalizedRect(m_drawStart, m_drawCurrent));
        break;
    default:
        break;
    }
    painter->restore();
}

void CanvasWidget::drawCopperPreview(QPainter* painter) {
    if (!m_isDrawingCopper) return;
    painter->save();
    painter->setPen(QPen(QColor("#ffaa00"), 0, Qt::DashLine));
    painter->setBrush(QColor(255, 170, 0, 30));
    painter->drawRect(normalizedRect(m_copperStart, m_copperCurrent));
    painter->restore();
}

void CanvasWidget::drawRoutingPreview(QPainter* painter) {
    if (!m_isRouting || !m_routeStartPin) return;
    const auto* comp = componentByReference(m_routeStartPin->reference);
    if (!comp) return;
    painter->save();
    painter->setPen(QPen(QColor("#38ff5e"), 0));
    painter->drawLine(QLineF(componentPinPosition(*comp, m_routeStartPin->pinNumber), m_routePreview));
    painter->restore();
}

void CanvasWidget::drawSelectionOverlay(QPainter* painter) {
    auto selections = selectedElements();
    if (selections.isEmpty()) return;

    painter->save();
    QPen outline(Qt::yellow, 0);
    outline.setStyle(Qt::DashLine);
    painter->setPen(outline);
    painter->setBrush(Qt::NoBrush);

    for (const auto& sel : selections) {
        const QString type = sel.value("type").toString();
        const int index = sel.value("index").toInt();
        if (type == "pad" && index >= 0 && index < m_fp.pads().size()) {
            const auto& pad = m_fp.pads().at(index);
            QRectF rect(pad.position().x() - pad.size().width() / 2.0,
                        pad.position().y() - pad.size().height() / 2.0,
                        pad.size().width(),
                        pad.size().height());
            painter->drawRect(rect);
        } else if (type == "pin" && index >= 0 && index < m_fp.pins().size()) {
            const auto& pin = m_fp.pins().at(index);
            painter->drawEllipse(pin.position(), pin.diameter() / 2.0, pin.diameter() / 2.0);
        } else if (type == "silk" && index >= 0 && index < m_fp.silks().size()) {
            painter->drawLine(m_fp.silks().at(index).line());
        } else if (type == "text" && index >= 0 && index < m_fp.texts().size()) {
            painter->drawRect(QRectF(m_fp.texts()[index].position() - QPointF(1, 1), QSizeF(2, 2)));
        } else if (type == "hole" && index >= 0 && index < m_fp.holes().size()) {
            const auto& hole = m_fp.holes().at(index);
            painter->drawEllipse(hole.position(), hole.drill() / 2.0, hole.drill() / 2.0);
        } else if (type == "shape" && index >= 0 && index < m_fp.shapes().size()) {
            const auto& shape = m_fp.shapes().at(index);
            switch (shape.type()) {
            case GraphicShapeType::Line:
                painter->drawLine(QLineF(shape.start(), shape.end()));
                break;
            case GraphicShapeType::Rectangle:
                painter->drawRect(shape.rect());
                break;
            case GraphicShapeType::Circle:
                painter->drawEllipse(shape.rect());
                break;
            }
        } else if (type == "component" && index >= 0 && index < m_fp.components().size()) {
            const auto& comp = m_fp.components().at(index);
            QPointF topLeft(comp.position().x() - comp.size().width() / 2.0,
                            comp.position().y() - comp.size().height() / 2.0);
            painter->drawRect(QRectF(topLeft, comp.size()));
        } else if (type == "copper" && index >= 0 && index < m_fp.pours().size()) {
            painter->drawRect(m_fp.pours().at(index).area());
        } else if (type == "net" && index >= 0 && index < m_fp.nets().size()) {
            const auto& net = m_fp.nets().at(index);
            QVector<QPointF> nodes;
            for (const auto& pin : net.pins()) {
                if (const auto* comp = componentByReference(pin.reference)) {
                    nodes.push_back(componentPinPosition(*comp, pin.pinNumber));
                }
            }
            for (int i = 1; i < nodes.size(); ++i) {
                painter->drawLine(QLineF(nodes[i - 1], nodes[i]));
            }
        }
    }

    painter->restore();
}

QVector<QVariantMap> CanvasWidget::selectedElements() const {
    QVector<QVariantMap> result;
    for (auto* item : scene()->selectedItems()) {
        QVariantMap map;
        map["type"] = item->data(kDataTypeRole).toString();
        map["index"] = item->data(kDataIndexRole).toInt();
        if (map["type"].toString() == "shape") {
            map["shapeType"] = item->data(kShapeTypeRole).toInt();
        }
        result.push_back(map);
    }
    return result;
}

void CanvasWidget::restoreSelection() {
    if (m_lastSelection.isEmpty()) return;
    m_blockSelectionSignals = true;
    for (auto* item : scene()->items()) {
        item->setSelected(false);
    }
    for (const auto& target : m_lastSelection) {
        const QString type = target.value("type").toString();
        const int index = target.value("index").toInt();
        for (auto* item : scene()->items()) {
            if (item->data(kDataTypeRole).toString() == type &&
                item->data(kDataIndexRole).toInt() == index) {
                item->setSelected(true);
                break;
            }
        }
    }
    m_blockSelectionSignals = false;
    if (!m_lastSelection.isEmpty()) {
        emit elementSelected(m_lastSelection.first());
    }
}

void CanvasWidget::deleteSelection() {
    if (scene()->selectedItems().isEmpty()) return;
    Footprint before = m_fp;
    QHash<QString, QVector<int>> indices;
    for (auto* item : scene()->selectedItems()) {
        const auto type = item->data(kDataTypeRole).toString();
        indices[type].push_back(item->data(kDataIndexRole).toInt());
    }
    auto eraseDescending = [](auto& container, QVector<int> indexList) {
        std::sort(indexList.begin(), indexList.end(), std::greater<int>());
        for (int idx : indexList) {
            if (idx >= 0 && idx < container.size()) {
                container.removeAt(idx);
            }
        }
    };
    eraseDescending(m_fp.pads(), indices["pad"]);
    eraseDescending(m_fp.pins(), indices["pin"]);
    eraseDescending(m_fp.silks(), indices["silk"]);
    eraseDescending(m_fp.texts(), indices["text"]);
    eraseDescending(m_fp.holes(), indices["hole"]);
    eraseDescending(m_fp.shapes(), indices["shape"]);
    eraseDescending(m_fp.components(), indices["component"]);
    eraseDescending(m_fp.pours(), indices["copper"]);
    eraseDescending(m_fp.nets(), indices["net"]);
    auto after = m_fp;
    if (m_stack) {
        m_stack->push({
            [this, after]() {
                m_fp = after;
                rebuildScene();
                emit footprintChanged(m_fp);
            },
            [this, before]() {
                m_fp = before;
                rebuildScene();
                emit footprintChanged(m_fp);
            }
        });
    } else {
        rebuildScene();
        emit footprintChanged(m_fp);
    }
}

void CanvasWidget::rebuildLayerFilter() {
    QStringList layers;
    for (const auto& group : m_fp.layerGroups()) {
        if (!group.isVisible()) continue;
        for (const auto& layer : group.layers()) {
            if (!layers.contains(layer)) {
                layers << layer;
            }
        }
    }
    m_visibleLayers = layers;
    m_visibleLayerSet = QSet<QString>(layers.begin(), layers.end());
    m_filterLayers = !layers.isEmpty();
    if (!layers.isEmpty() && !layers.contains(m_activeLayer)) {
        m_activeLayer = layers.first();
    }
}

void CanvasWidget::commitFootprintChange(const Footprint& before) {
    auto after = m_fp;
    if (m_stack) {
        m_stack->push({
            [this, after]() {
                m_fp = after;
                rebuildScene();
                emit footprintChanged(m_fp);
            },
            [this, before]() {
                m_fp = before;
                rebuildScene();
                emit footprintChanged(m_fp);
            }
        });
    } else {
        rebuildScene();
        emit footprintChanged(m_fp);
    }
}

QString CanvasWidget::nextReferenceFor(const QString& footprintName) {
    const QString prefix = defaultReferencePrefix(footprintName);
    int count = m_referenceCount.value(prefix, 0) + 1;
    m_referenceCount[prefix] = count;
    return QStringLiteral("%1%2").arg(prefix).arg(count);
}

QString CanvasWidget::nextNetName() {
    return QStringLiteral("NET%1").arg(m_netCounter++);
}

QPointF CanvasWidget::componentPinPosition(const ComponentInstance& component, int pinNumber) const {
    return component.pinScenePosition(pinNumber);
}

std::optional<NetPinRef> CanvasWidget::hitTestPin(const QPointF& pos) const {
    for (const auto& component : m_fp.components()) {
        for (const auto& pin : component.pins()) {
            const QPointF pinPos = component.pinScenePosition(pin.number);
            if (QLineF(pinPos, pos).length() <= kPinHitRadius) {
                return NetPinRef{component.reference(), pin.number};
            }
        }
    }
    return std::nullopt;
}

const ComponentInstance* CanvasWidget::componentByReference(const QString& ref) const {
    for (const auto& component : m_fp.components()) {
        if (component.reference() == ref) {
            return &component;
        }
    }
    return nullptr;
}

int CanvasWidget::componentIndex(const QString& ref) const {
    for (int i = 0; i < m_fp.components().size(); ++i) {
        if (m_fp.components().at(i).reference() == ref) {
            return i;
        }
    }
    return -1;
}

bool CanvasWidget::isLayerVisible(const QString& layer) const {
    if (!m_filterLayers || layer.isEmpty()) return true;
    return m_visibleLayerSet.contains(layer);
}

void CanvasWidget::rebuildReferenceCounters() {
    m_referenceCount.clear();
    for (const auto& component : m_fp.components()) {
        QString prefix;
        QString digits;
        for (const auto& ch : component.reference()) {
            if (ch.isLetter()) {
                prefix += ch;
            } else if (ch.isDigit()) {
                digits += ch;
            }
        }
        if (prefix.isEmpty()) prefix = QStringLiteral("U");
        int value = digits.toInt();
        m_referenceCount[prefix] = std::max(m_referenceCount.value(prefix, 0), value);
    }
}

void CanvasWidget::ensureNetCounterFromExisting() {
    m_netCounter = 1;
    for (const auto& net : m_fp.nets()) {
        if (net.name().startsWith(QStringLiteral("NET"))) {
            bool ok = false;
            const int num = net.name().mid(3).toInt(&ok);
            if (ok) {
                m_netCounter = std::max(m_netCounter, num + 1);
            }
        }
    }
}
