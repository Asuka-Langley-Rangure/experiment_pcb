#include "core/DesignRuleChecker.h"

#include <QLineF>
#include <QObject>

QStringList DesignRuleChecker::run(const Footprint& fp,
                                   double minClearance,
                                   double minHoleDrill,
                                   double minSilkWidth) {
    QStringList warnings;

    for (const auto& pad : fp.pads()) {
        if (pad.clearance() < minClearance) {
            warnings << QObject::tr("焊盘 %1 安全间距 %2mm 低于阈值 %3mm")
                            .arg(pad.number())
                            .arg(pad.clearance(), 0, 'f', 3)
                            .arg(minClearance, 0, 'f', 3);
        }
        if (pad.drill() > 0 && pad.drill() < minHoleDrill) {
            warnings << QObject::tr("焊盘 %1 钻孔 %2mm 低于最小钻孔 %3mm")
                            .arg(pad.number())
                            .arg(pad.drill(), 0, 'f', 3)
                            .arg(minHoleDrill, 0, 'f', 3);
        }
    }

    for (int i = 0; i < fp.pads().size(); ++i) {
        for (int j = i + 1; j < fp.pads().size(); ++j) {
            const auto& a = fp.pads()[i];
            const auto& b = fp.pads()[j];
            double dist = QLineF(a.position(), b.position()).length();
            if (dist < minClearance) {
                warnings << QObject::tr("焊盘 %1 与 %2 中心距 %3mm 低于 %4mm")
                                .arg(a.number())
                                .arg(b.number())
                                .arg(dist, 0, 'f', 3)
                                .arg(minClearance, 0, 'f', 3);
            }
        }
    }

    for (const auto& pin : fp.pins()) {
        if (pin.clearance() < minClearance) {
            warnings << QObject::tr("引脚 %1 安全间距 %2mm 低于阈值 %3mm")
                            .arg(pin.number())
                            .arg(pin.clearance(), 0, 'f', 3)
                            .arg(minClearance, 0, 'f', 3);
        }
        if (pin.throughHole() && pin.diameter() < minHoleDrill) {
            warnings << QObject::tr("引脚 %1 钻孔直径 %2mm 低于最小值 %3mm")
                            .arg(pin.number())
                            .arg(pin.diameter(), 0, 'f', 3)
                            .arg(minHoleDrill, 0, 'f', 3);
        }
    }

    for (const auto& hole : fp.holes()) {
        if (hole.drill() < minHoleDrill) {
            warnings << QObject::tr("安装孔 (%1,%2) 钻孔 %3mm 低于最小值 %4mm")
                            .arg(hole.position().x(), 0, 'f', 2)
                            .arg(hole.position().y(), 0, 'f', 2)
                            .arg(hole.drill(), 0, 'f', 3)
                            .arg(minHoleDrill, 0, 'f', 3);
        }
    }

    for (int i = 0; i < fp.silks().size(); ++i) {
        if (fp.silks()[i].width() < minSilkWidth) {
            warnings << QObject::tr("丝印线段 %1 线宽 %2mm 小于最小线宽 %3mm")
                            .arg(i + 1)
                            .arg(fp.silks()[i].width(), 0, 'f', 3)
                            .arg(minSilkWidth, 0, 'f', 3);
        }
    }

    return warnings;
}

