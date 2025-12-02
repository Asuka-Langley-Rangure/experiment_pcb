#include "ui/LibraryPanel.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

LibraryPanel::LibraryPanel(QWidget* parent)
    : QWidget(parent) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);

    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(tr("搜索封装..."));
    connect(m_search, &QLineEdit::textChanged, this, &LibraryPanel::onSearchTextChanged);
    layout->addWidget(m_search);

    m_list = new QListWidget(this);
    connect(m_list, &QListWidget::itemDoubleClicked, this, [&](QListWidgetItem*) { onItemActivated(); });
    layout->addWidget(m_list, 1);

    auto buttons = new QHBoxLayout();
    m_newButton = new QPushButton(tr("新建"), this);
    m_deleteButton = new QPushButton(tr("删除"), this);
    m_placeButton = new QPushButton(tr("添加到画布"), this);
    connect(m_newButton, &QPushButton::clicked, this, &LibraryPanel::onNewClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &LibraryPanel::onDeleteClicked);
    connect(m_placeButton, &QPushButton::clicked, this, &LibraryPanel::onPlaceClicked);
    buttons->addWidget(m_newButton);
    buttons->addWidget(m_deleteButton);
    buttons->addWidget(m_placeButton);
    layout->addLayout(buttons);
}

void LibraryPanel::setLibrary(FootprintLibrary* library) {
    m_library = library;
    if (!m_library) return;
    connect(m_library, &FootprintLibrary::libraryChanged, this, &LibraryPanel::refreshList);
    refreshList();
}

void LibraryPanel::refreshList() {
    m_list->clear();
    if (!m_library) return;
    auto keyword = m_search->text();
    const auto items = m_library->filtered(keyword);
    for (const auto& meta : items) {
        auto item = new QListWidgetItem(meta.name, m_list);
        item->setData(Qt::UserRole, meta.name);
        item->setToolTip(tr("版本: %1").arg(meta.version));
    }
}

void LibraryPanel::onSearchTextChanged(const QString&) {
    refreshList();
}

void LibraryPanel::onItemActivated() {
    auto* current = m_list->currentItem();
    if (!current) return;
    emit footprintRequested(current->data(Qt::UserRole).toString());
}

void LibraryPanel::onNewClicked() {
    emit newFootprintRequested();
}

void LibraryPanel::onDeleteClicked() {
    auto* current = m_list->currentItem();
    if (!current) return;
    emit deleteFootprintRequested(current->data(Qt::UserRole).toString());
}

void LibraryPanel::onPlaceClicked() {
    auto* current = m_list->currentItem();
    if (!current) return;
    emit placeFootprintRequested(current->data(Qt::UserRole).toString());
}




