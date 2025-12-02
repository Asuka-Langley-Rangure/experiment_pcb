#pragma once

#include "core/Footprint.h"

#include <QObject>
#include <QStringList>

struct FootprintMeta {
    QString name;
    QString path;
    int version{1};
};

class FootprintLibrary : public QObject {
    Q_OBJECT
public:
    explicit FootprintLibrary(QObject* parent = nullptr);

    void setRootPath(const QString& path);
    QString rootPath() const;

    const QVector<FootprintMeta>& items() const;
    QVector<FootprintMeta> filtered(const QString& keyword) const;

    bool save(const Footprint& fp, QString* error = nullptr);
    bool remove(const QString& name, QString* error = nullptr);
    Footprint load(const QString& name, QString* error = nullptr) const;
    bool exportLibrary(QString* error = nullptr) const;

    void refresh();

signals:
    void libraryChanged();

private:
    QString filePathFor(const QString& name) const;
    QString exportFilePath() const;
    void ensureRoot() const;

    QString m_rootPath;
    QVector<FootprintMeta> m_items;
};



