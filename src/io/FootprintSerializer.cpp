#include "io/FootprintSerializer.h"

#include <QFile>
#include <QJsonDocument>

namespace FootprintSerializer {

QByteArray toByteArray(const Footprint& fp) {
    QJsonDocument doc(fp.toJson());
    return doc.toJson(QJsonDocument::Indented);
}

Footprint fromByteArray(const QByteArray& data, QString* error) {
    QJsonParseError parseError;
    auto doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (error) *error = parseError.errorString();
        return {};
    }
    if (!doc.isObject()) {
        if (error) *error = QObject::tr("Footprint JSON 必须是对象");
        return {};
    }
    return Footprint::fromJson(doc.object(), error);
}

bool saveToFile(const Footprint& fp, const QString& filePath, QString* error) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) *error = file.errorString();
        return false;
    }
    const auto bytes = toByteArray(fp);
    if (file.write(bytes) != bytes.size()) {
        if (error) *error = QObject::tr("写入文件失败");
        return false;
    }
    return true;
}

Footprint loadFromFile(const QString& filePath, QString* error) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) *error = file.errorString();
        return {};
    }
    return fromByteArray(file.readAll(), error);
}

}




