#pragma once

#include <QMainWindow>

#include "core/CommandStack.h"
#include "core/DesignRuleChecker.h"
#include "core/Footprint.h"
#include "io/FootprintLibrary.h"

class CanvasWidget;
class PropertyPanel;
class LibraryPanel;
class QAction;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void setupUi();
    void setupMenus();
    void connectSignals();
    void loadInitialFootprint();

    void setStatus(const QString& text);
    void updateTitle();

    Footprint m_current;
    CommandStack m_commands;
    FootprintLibrary m_library;

    CanvasWidget* m_canvas{nullptr};
    PropertyPanel* m_properties{nullptr};
    LibraryPanel* m_libraryPanel{nullptr};

    QAction* m_actionUndo{nullptr};
    QAction* m_actionRedo{nullptr};
    QAction* m_actionSave{nullptr};
    QAction* m_actionOpen{nullptr};
    QAction* m_actionDRC{nullptr};
};



