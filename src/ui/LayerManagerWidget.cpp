#include "ui/LayerManagerWidget.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSignalBlocker>
#include <algorithm>

LayerManagerWidget::LayerManagerWidget(QWidget* parent)
    : QWidget(parent) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    auto title = new QLabel(tr("层组管理"), this);
    title->setStyleSheet("font-weight: bold;");
    layout->addWidget(title);

    m_list = new QListWidget(this);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(m_list, 1);

    auto buttonRow = new QHBoxLayout();
    m_addButton = new QPushButton(tr("新增"), this);
    m_removeButton = new QPushButton(tr("删除"), this);
    buttonRow->addWidget(m_addButton);
    buttonRow->addWidget(m_removeButton);
    layout->addLayout(buttonRow);

    auto layerRow = new QHBoxLayout();
    layerRow->addWidget(new QLabel(tr("工作层:"), this));
    m_activeLayer = new QComboBox(this);
    layerRow->addWidget(m_activeLayer, 1);
    layout->addLayout(layerRow);

    connect(m_addButton, &QPushButton::clicked, this, [&]() {
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("新增层组"), tr("名称"), QLineEdit::Normal, QString(), &ok);
        if (!ok || name.isEmpty()) return;
        const QString layersText = QInputDialog::getText(this, tr("层列表"), tr("以逗号分隔的层名称"), QLineEdit::Normal, QStringLiteral("Top"), &ok);
        if (!ok) return;
        QStringList layers;
        for (const auto& token : layersText.split(',', Qt::SkipEmptyParts)) {
            layers << token.trimmed();
        }
        if (layers.isEmpty()) layers << QStringLiteral("Top");
        m_groups.push_back(LayerGroup(name, layers, true));
        refreshList();
        emit groupsChanged(m_groups);
    });

    connect(m_removeButton, &QPushButton::clicked, this, [&]() {
        auto* current = m_list->currentItem();
        if (!current) return;
        const QString name = current->text();
        m_groups.erase(std::remove_if(m_groups.begin(), m_groups.end(), [&](const LayerGroup& g) {
            return g.name() == name;
        }), m_groups.end());
        refreshList();
        emit groupsChanged(m_groups);
    });

    connect(m_activeLayer, &QComboBox::currentTextChanged, this, [&](const QString& text) {
        if (text.isEmpty()) return;
        emit activeLayerChanged(text);
    });

    connect(m_list, &QListWidget::itemChanged, this, [&]() {
        for (int i = 0; i < m_list->count(); ++i) {
            auto* item = m_list->item(i);
            for (auto& group : m_groups) {
                if (group.name() == item->text()) {
                    group.setVisible(item->checkState() == Qt::Checked);
                }
            }
        }
        emit visibleLayersChanged(currentVisibleLayers());
        emit groupsChanged(m_groups);
    });
}

void LayerManagerWidget::setLayerGroups(const QVector<LayerGroup>& groups) {
    m_groups = groups;
    if (m_groups.isEmpty()) {
        m_groups = LayerGroup::defaultGroups();
    }
    refreshList();
}

QVector<LayerGroup> LayerManagerWidget::layerGroups() const {
    return m_groups;
}

void LayerManagerWidget::refreshList() {
    QSignalBlocker blocker(m_list);
    m_list->clear();
    for (const auto& group : m_groups) {
        auto* item = new QListWidgetItem(group.name(), m_list);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(group.isVisible() ? Qt::Checked : Qt::Unchecked);
        item->setToolTip(group.layers().join(", "));
    }
    rebuildActiveLayerChoices();
    emit visibleLayersChanged(currentVisibleLayers());
}

QStringList LayerManagerWidget::currentVisibleLayers() const {
    QStringList layers;
    for (const auto& group : m_groups) {
        if (!group.isVisible()) continue;
        for (const auto& layer : group.layers()) {
            if (!layers.contains(layer)) layers << layer;
        }
    }
    return layers;
}

void LayerManagerWidget::rebuildActiveLayerChoices() {
    QSignalBlocker blocker(m_activeLayer);
    QString current = m_activeLayer->currentText();
    m_activeLayer->clear();
    QStringList uniqueLayers;
    for (const auto& group : m_groups) {
        for (const auto& layer : group.layers()) {
            if (!uniqueLayers.contains(layer)) {
                uniqueLayers << layer;
            }
        }
    }
    if (uniqueLayers.isEmpty()) uniqueLayers << QStringLiteral("Top");
    m_activeLayer->addItems(uniqueLayers);
    int index = m_activeLayer->findText(current);
    if (index >= 0) {
        m_activeLayer->setCurrentIndex(index);
    } else {
        m_activeLayer->setCurrentIndex(0);
        emit activeLayerChanged(m_activeLayer->currentText());
    }
}
