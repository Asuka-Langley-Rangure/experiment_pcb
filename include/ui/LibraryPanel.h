#pragma once

#include <QWidget>

#include "io/FootprintLibrary.h"

class QListWidget;
class QLineEdit;
class QPushButton;

class LibraryPanel : public QWidget {
    Q_OBJECT
public:
    explicit LibraryPanel(QWidget* parent = nullptr);

    void setLibrary(FootprintLibrary* library);

signals:
    void footprintRequested(const QString& name);
    void newFootprintRequested();
    void deleteFootprintRequested(const QString& name);
    void placeFootprintRequested(const QString& name);

private slots:
    void refreshList();
    void onSearchTextChanged(const QString& text);
    void onItemActivated();
    void onNewClicked();
    void onDeleteClicked();
    void onPlaceClicked();

private:
    FootprintLibrary* m_library{nullptr};
    QListWidget* m_list{nullptr};
    QLineEdit* m_search{nullptr};
    QPushButton* m_newButton{nullptr};
    QPushButton* m_deleteButton{nullptr};
    QPushButton* m_placeButton{nullptr};
};




