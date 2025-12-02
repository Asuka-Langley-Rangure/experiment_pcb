#pragma once

#include <QWidget>

#include "core/LayerGroup.h"

QT_BEGIN_NAMESPACE
class QListWidget;
class QPushButton;
class QComboBox;
QT_END_NAMESPACE

class LayerManagerWidget : public QWidget {
    Q_OBJECT
public:
    explicit LayerManagerWidget(QWidget* parent = nullptr);

    void setLayerGroups(const QVector<LayerGroup>& groups);
    QVector<LayerGroup> layerGroups() const;

signals:
    void visibleLayersChanged(const QStringList& layers);
    void groupsChanged(const QVector<LayerGroup>& groups);
    void activeLayerChanged(const QString& layer);

private:
    void refreshList();
    void rebuildActiveLayerChoices();
    QStringList currentVisibleLayers() const;

    QListWidget* m_list{nullptr};
    QPushButton* m_addButton{nullptr};
    QPushButton* m_removeButton{nullptr};
    QComboBox* m_activeLayer{nullptr};
    QVector<LayerGroup> m_groups;
};
