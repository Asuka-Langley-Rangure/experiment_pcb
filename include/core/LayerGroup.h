#pragma once

#include <QJsonObject>
#include <QString>
#include <QStringList>
#include <QVector>

class LayerGroup {
public:
    LayerGroup() = default;
    LayerGroup(QString name, QStringList layers, bool visible = true);

    const QString& name() const;
    void setName(const QString& name);

    QStringList layers() const;
    void setLayers(const QStringList& layers);

    bool isVisible() const;
    void setVisible(bool visible);

    QJsonObject toJson() const;
    static LayerGroup fromJson(const QJsonObject& obj);
    static QVector<LayerGroup> defaultGroups();

private:
    QString m_name{"Top"};
    QStringList m_layers{QStringLiteral("Top")};
    bool m_visible{true};
};
