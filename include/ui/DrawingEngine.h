#pragma once

#include <QColor>
#include <QPainter>

#include "core/Footprint.h"

class DrawingEngine {
public:
    static void drawFootprint(QPainter* painter, const Footprint& fp);

private:
    static void drawPad(QPainter* painter, const Pad& pad);
    static void drawPin(QPainter* painter, const Pin& pin);
    static void drawSilk(QPainter* painter, const SilkLine& silk);
    static void drawText(QPainter* painter, const TextLabel& text);
    static void drawHole(QPainter* painter, const MountHole& hole);
    static void drawShape(QPainter* painter, const GraphicShape& shape);
};

