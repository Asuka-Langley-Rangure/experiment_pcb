#pragma once

#include <QString>

#include "core/Footprint.h"

namespace FootprintSerializer {
QByteArray toByteArray(const Footprint& fp);
Footprint fromByteArray(const QByteArray& data, QString* error = nullptr);
bool saveToFile(const Footprint& fp, const QString& filePath, QString* error = nullptr);
Footprint loadFromFile(const QString& filePath, QString* error = nullptr);
}




