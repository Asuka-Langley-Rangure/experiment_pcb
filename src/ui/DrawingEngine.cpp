#include "ui/DrawingEngine.h"

#include <QFontMetricsF>

namespace {
constexpr double kDefaultLineWidth = 0.15;
QColor layerColor(const QString& layer) {
    if (layer.compare(QStringLiteral("Bottom"), Qt::CaseInsensitive) == 0) {
        return QColor("#1f77b4");
    }
    return QColor("#ffa726");
}
}

void DrawingEngine::drawFootprint(QPainter* painter, const Footprint& fp) {
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    for (const auto& silk : fp.silks()) {
        drawSilk(painter, silk);
    }
    for (const auto& pad : fp.pads()) {
        drawPad(painter, pad);
    }
    for (const auto& pin : fp.pins()) {
        drawPin(painter, pin);
    }
    for (const auto& shape : fp.shapes()) {
        drawShape(painter, shape);
    }
    for (const auto& hole : fp.holes()) {
        drawHole(painter, hole);
    }
    for (const auto& text : fp.texts()) {
        drawText(painter, text);
    }

    painter->restore();
}

void DrawingEngine::drawPad(QPainter* painter, const Pad& pad) {
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(layerColor(pad.layer()));
    const QRectF rect(pad.position().x() - pad.size().width() / 2.0,
                      pad.position().y() - pad.size().height() / 2.0,
                      pad.size().width(),
                      pad.size().height());
    painter->drawRect(rect);
    if (pad.drill() > 0.0) {
        painter->setPen(QPen(Qt::black, 0));
        painter->setBrush(Qt::black);
        painter->drawEllipse(pad.position(), pad.drill() / 2.0, pad.drill() / 2.0);
    }
    painter->restore();
}

void DrawingEngine::drawPin(QPainter* painter, const Pin& pin) {
    painter->save();
    painter->setPen(QPen(layerColor(pin.layer()), 0));
    painter->setBrush(Qt::NoBrush);
    double radius = pin.diameter() / 2.0;
    painter->drawEllipse(pin.position(), radius, radius);
    painter->restore();
}

void DrawingEngine::drawSilk(QPainter* painter, const SilkLine& silk) {
    painter->save();
    painter->setPen(QPen(silk.color(), silk.width() > 0 ? silk.width() : kDefaultLineWidth));
    painter->drawLine(silk.line());
    painter->restore();
}

void DrawingEngine::drawText(QPainter* painter, const TextLabel& text) {
    painter->save();
    QFont font(text.fontFamily(), 10);
    font.setPointSizeF(text.size() * 4); // scale for visibility
    painter->setFont(font);
    painter->setPen(QPen(Qt::white, 0));
    painter->drawText(text.position(), text.text());
    painter->restore();
}

void DrawingEngine::drawHole(QPainter* painter, const MountHole& hole) {
    painter->save();
    painter->setPen(QPen(Qt::gray, 0, Qt::DashLine));
    painter->setBrush(Qt::NoBrush);
    painter->drawEllipse(hole.position(), hole.drill() / 2.0, hole.drill() / 2.0);
    painter->restore();
}

void DrawingEngine::drawShape(QPainter* painter, const GraphicShape& shape) {
    painter->save();
    QPen pen(shape.color(), shape.lineWidth() > 0 ? shape.lineWidth() : kDefaultLineWidth);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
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
    painter->restore();
}

