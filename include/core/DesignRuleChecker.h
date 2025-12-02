#pragma once

#include <QStringList>

#include "core/Footprint.h"

class DesignRuleChecker {
public:
    static QStringList run(const Footprint& fp,
                           double minClearance = 0.2,
                           double minHoleDrill = 0.5,
                           double minSilkWidth = 0.12);
};


