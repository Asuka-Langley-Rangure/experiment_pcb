#include "io/FootprintLibrary.h"

#include "io/FootprintSerializer.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QDateTime>
#include <algorithm>

FootprintLibrary::FootprintLibrary(QObject* parent)
    : QObject(parent) {}

void FootprintLibrary::setRootPath(const QString& path) {
    m_rootPath = path;
    refresh();
}

QString FootprintLibrary::rootPath() const { return m_rootPath; }

const QVector<FootprintMeta>& FootprintLibrary::items() const { return m_items; }

QVector<FootprintMeta> FootprintLibrary::filtered(const QString& keyword) const {
    if (keyword.isEmpty()) return m_items;
    QVector<FootprintMeta> matches;
    for (const auto& item : m_items) {
        if (item.name.contains(keyword, Qt::CaseInsensitive)) {
            matches.push_back(item);
        }
    }
    return matches;
}

bool FootprintLibrary::save(const Footprint& fp, QString* error) {
    ensureRoot();
    auto path = filePathFor(fp.name());
    auto existing = std::find_if(m_items.begin(), m_items.end(), [&](const auto& meta) {
        return meta.name == fp.name();
    });
    int version = 1;
    if (existing != m_items.end()) {
        version = existing->version + 1;
    }
    if (!FootprintSerializer::saveToFile(fp, path, error)) {
        return false;
    }
    if (existing != m_items.end()) {
        existing->version = version;
    } else {
        m_items.push_back({fp.name(), path, version});
    }
    emit libraryChanged();
    if (!exportLibrary(error)) {
        return false;
    }
    return true;
}

bool FootprintLibrary::remove(const QString& name, QString* error) {
    auto path = filePathFor(name);
    if (!QFile::exists(path)) return true;
    if (!QFile::remove(path)) {
        if (error) *error = QObject::tr("无法删除文件 %1").arg(path);
        return false;
    }
    m_items.erase(std::remove_if(m_items.begin(), m_items.end(), [&](const auto& meta) {
        return meta.name == name;
    }), m_items.end());
    emit libraryChanged();
    if (!exportLibrary(error)) {
        return false;
    }
    return true;
}

Footprint FootprintLibrary::load(const QString& name, QString* error) const {
    return FootprintSerializer::loadFromFile(filePathFor(name), error);
}

void FootprintLibrary::refresh() {
    ensureRoot();
    m_items.clear();
    QDir dir(m_rootPath);
    const auto files = dir.entryInfoList(QStringList() << "*.json", QDir::Files);
    for (const auto& info : files) {
        if (info.fileName().compare(QStringLiteral("library.json"), Qt::CaseInsensitive) == 0) {
            continue;
        }
        FootprintMeta meta;
        meta.name = info.baseName();
        meta.path = info.absoluteFilePath();
        meta.version = 1;
        m_items.push_back(meta);
    }
    emit libraryChanged();
}

QString FootprintLibrary::filePathFor(const QString& name) const {
    return QDir(m_rootPath).absoluteFilePath(name + ".json");
}

QString FootprintLibrary::exportFilePath() const {
    return QDir(m_rootPath).absoluteFilePath(QStringLiteral("library.json"));
}

bool FootprintLibrary::exportLibrary(QString* error) const {
    ensureRoot();
    QJsonArray array;
    for (const auto& meta : m_items) {
        QString loadError;
        auto fp = FootprintSerializer::loadFromFile(meta.path, &loadError);
        if (!loadError.isEmpty()) {
            if (error) *error = loadError;
            return false;
        }
        array.append(fp.toJson());
    }
    QJsonObject root{
        {"generatedAt", QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
        {"count", array.size()},
        {"footprints", array}
    };

    QFile file(exportFilePath());
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) *error = file.errorString();
        return false;
    }
    QJsonDocument doc(root);
    file.write(doc.toJson(QJsonDocument::Indented));
    return true;
}

void FootprintLibrary::ensureRoot() const {
    QDir dir(m_rootPath);
    if (!dir.exists()) {
        dir.mkpath(QStringLiteral("."));
    }
}

