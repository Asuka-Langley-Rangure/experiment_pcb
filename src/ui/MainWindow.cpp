#include "ui/MainWindow.h"

#include "io/FootprintSerializer.h"
#include "ui/CanvasWidget.h"
#include "ui/LayerManagerWidget.h"
#include "ui/LibraryPanel.h"
#include "ui/PropertyPanel.h"

#include <QAction>
#include <QActionGroup>
#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

namespace {
QString resourcesRoot() {
    return QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("resources/footprints");
}
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_library(this) {
    setWindowTitle(tr("PCB Footprint Studio"));
    resize(1280, 720);
    setupUi();
    setupMenus();
    connectSignals();

    m_library.setRootPath(resourcesRoot());
    loadInitialFootprint();
}

void MainWindow::setupUi() {
    auto splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);

    auto leftPane = new QWidget(splitter);
    auto leftLayout = new QVBoxLayout(leftPane);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    m_layerManager = new LayerManagerWidget(leftPane);
    m_libraryPanel = new LibraryPanel(leftPane);
    leftLayout->addWidget(m_layerManager);
    leftLayout->addWidget(m_libraryPanel, 1);
    splitter->addWidget(leftPane);

    m_canvas = new CanvasWidget(splitter);
    m_canvas->setCommandStack(&m_commands);
    splitter->addWidget(m_canvas);

    m_properties = new PropertyPanel(splitter);
    splitter->addWidget(m_properties);

    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 3);
    splitter->setStretchFactor(2, 1);

    setCentralWidget(splitter);

    statusBar()->showMessage(tr("就绪"));
}

void MainWindow::setupMenus() {
    auto fileMenu = menuBar()->addMenu(tr("文件"));
    m_actionOpen = fileMenu->addAction(tr("打开..."));
    m_actionSave = fileMenu->addAction(tr("保存"));

    auto editMenu = menuBar()->addMenu(tr("编辑"));
    m_actionUndo = editMenu->addAction(tr("撤销"));
    m_actionRedo = editMenu->addAction(tr("重做"));

    auto checkMenu = menuBar()->addMenu(tr("校验"));
    m_actionDRC = checkMenu->addAction(tr("设计规则检查"));

    auto toolBar = addToolBar(tr("工具"));
    auto selectAction = toolBar->addAction(tr("选择"));
    auto padAction = toolBar->addAction(tr("焊盘"));
    auto pinAction = toolBar->addAction(tr("引脚"));
    auto silkAction = toolBar->addAction(tr("丝印"));
    auto textAction = toolBar->addAction(tr("文本"));
    auto holeAction = toolBar->addAction(tr("安装孔"));
    auto lineAction = toolBar->addAction(tr("线段"));
    auto rectAction = toolBar->addAction(tr("矩形"));
    auto circleAction = toolBar->addAction(tr("圆形"));
    m_actionPlaceComponent = toolBar->addAction(tr("元件"));
    m_actionWire = toolBar->addAction(tr("布线"));
    m_actionCopper = toolBar->addAction(tr("覆铜"));
    m_actionAutoLayout = toolBar->addAction(tr("自动布局"));

    selectAction->setCheckable(true);
    padAction->setCheckable(true);
    pinAction->setCheckable(true);
    silkAction->setCheckable(true);
    textAction->setCheckable(true);
    holeAction->setCheckable(true);
    lineAction->setCheckable(true);
    rectAction->setCheckable(true);
    circleAction->setCheckable(true);
    m_actionPlaceComponent->setCheckable(true);
    m_actionWire->setCheckable(true);
    m_actionCopper->setCheckable(true);

    auto group = new QActionGroup(this);
    group->setExclusive(true);
    group->addAction(selectAction);
    group->addAction(padAction);
    group->addAction(pinAction);
    group->addAction(silkAction);
    group->addAction(textAction);
    group->addAction(holeAction);
    group->addAction(lineAction);
    group->addAction(rectAction);
    group->addAction(circleAction);
    group->addAction(m_actionPlaceComponent);
    group->addAction(m_actionWire);
    group->addAction(m_actionCopper);
    selectAction->setChecked(true);

    connect(selectAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Select); });
    connect(padAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Pad); });
    connect(pinAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Pin); });
    connect(silkAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Silk); });
    connect(textAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Text); });
    connect(holeAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Hole); });
    connect(lineAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::LineShape); });
    connect(rectAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::RectShape); });
    connect(circleAction, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::CircleShape); });
    connect(m_actionPlaceComponent, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::PlaceComponent); });
    connect(m_actionWire, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::Wire); });
    connect(m_actionCopper, &QAction::triggered, this, [&]() { m_canvas->setTool(CanvasWidget::Tool::CopperPour); });
    connect(m_actionAutoLayout, &QAction::triggered, m_canvas, &CanvasWidget::autoArrangeSelectedComponents);
}

void MainWindow::connectSignals() {
    connect(m_actionUndo, &QAction::triggered, this, [&]() {
        m_commands.undo();
        m_current = m_canvas->footprint();
        m_properties->loadFootprint(m_current);
        updateTitle();
    });
    connect(m_actionRedo, &QAction::triggered, this, [&]() {
        m_commands.redo();
        m_current = m_canvas->footprint();
        m_properties->loadFootprint(m_current);
        updateTitle();
    });

    connect(m_actionSave, &QAction::triggered, this, [&]() {
        const QString defaultDir = resourcesRoot();
        const QString suggested = QDir(defaultDir).absoluteFilePath(m_current.name() + ".json");
        const QString filePath = QFileDialog::getSaveFileName(this, tr("保存封装"), suggested, tr("Footprint (*.json)"));
        if (filePath.isEmpty()) return;

        QString error;
        if (!FootprintSerializer::saveToFile(m_current, filePath, &error)) {
            QMessageBox::warning(this, tr("保存失败"), error);
            return;
        }

        QFileInfo info(filePath);
        if (!info.baseName().isEmpty()) {
            m_current.setName(info.baseName());
        }

        QString backupError;
        if (!m_library.save(m_current, &backupError)) {
            QMessageBox::warning(this, tr("备份失败"), backupError);
        }
        statusBar()->showMessage(tr("已保存到 %1，并同步备份").arg(filePath), 3000);
    });
    connect(m_actionOpen, &QAction::triggered, this, [&]() {
        auto path = QFileDialog::getOpenFileName(this, tr("打开封装"), resourcesRoot(), "*.json");
        if (path.isEmpty()) return;
        QString error;
        auto fp = FootprintSerializer::loadFromFile(path, &error);
        if (!error.isEmpty()) {
            QMessageBox::warning(this, tr("打开失败"), error);
            return;
        }
        m_current = fp;
        m_canvas->setFootprint(m_current);
        m_properties->loadFootprint(m_current);
        m_layerManager->setLayerGroups(m_current.layerGroups());
        updateTitle();
    });

    connect(m_actionDRC, &QAction::triggered, this, [&]() {
        const auto warnings = DesignRuleChecker::run(m_current);
        if (warnings.isEmpty()) {
            QMessageBox::information(this, tr("设计规则检查"), tr("通过：未发现违规。"));
        } else {
            QMessageBox::warning(this, tr("设计规则检查"), warnings.join('\n'));
        }
    });

    connect(m_canvas, &CanvasWidget::footprintChanged, this, [&](const Footprint& fp) {
        m_current = fp;
        m_properties->loadFootprint(m_current);
        m_layerManager->setLayerGroups(m_current.layerGroups());
        updateTitle();
    });
    connect(m_canvas, &CanvasWidget::cursorPositionChanged, this, [&](const QPointF& pos) {
        statusBar()->showMessage(tr("X:%1 Y:%2").arg(pos.x(), 0, 'f', 2).arg(pos.y(), 0, 'f', 2));
    });
    connect(m_canvas, &CanvasWidget::elementSelected, m_properties, &PropertyPanel::loadSelection);

    connect(m_properties, &PropertyPanel::footprintModified, this, [&](const Footprint& fp) {
        Footprint before = m_current;
        Footprint after = fp;
        if (m_commands.canUndo()) {
            // noop, just to silence warnings
        }
        if (m_current.toJson() == fp.toJson()) return;
        m_commands.push({
            [this, after]() {
                m_current = after;
                m_canvas->setFootprint(m_current);
                m_properties->loadFootprint(m_current);
                updateTitle();
            },
            [this, before]() {
                m_current = before;
                m_canvas->setFootprint(m_current);
                m_properties->loadFootprint(m_current);
                updateTitle();
            }
        });
    });

    connect(m_libraryPanel, &LibraryPanel::footprintRequested, this, [&](const QString& name) {
        QString error;
        auto fp = m_library.load(name, &error);
        if (!error.isEmpty()) {
            QMessageBox::warning(this, tr("加载失败"), error);
            return;
        }
        m_current = fp;
        m_canvas->setFootprint(m_current);
        m_properties->loadFootprint(m_current);
        m_layerManager->setLayerGroups(m_current.layerGroups());
        updateTitle();
    });

    connect(m_libraryPanel, &LibraryPanel::newFootprintRequested, this, [&]() {
        Footprint fp(tr("NewFootprint"));
        fp.setDescription(tr("新的封装"));
        m_current = fp;
        m_canvas->setFootprint(m_current);
        m_properties->loadFootprint(m_current);
        m_layerManager->setLayerGroups(m_current.layerGroups());
        updateTitle();
    });

    connect(m_libraryPanel, &LibraryPanel::deleteFootprintRequested, this, [&](const QString& name) {
        QString error;
        if (!m_library.remove(name, &error)) {
            QMessageBox::warning(this, tr("删除失败"), error);
        }
    });

    connect(m_libraryPanel, &LibraryPanel::placeFootprintRequested, this, [&](const QString& name) {
        QString error;
        auto fp = m_library.load(name, &error);
        if (!error.isEmpty()) {
            QMessageBox::warning(this, tr("加载失败"), error);
            return;
        }
        m_canvas->setComponentPrototype(fp);
        m_canvas->setTool(CanvasWidget::Tool::PlaceComponent);
        if (m_actionPlaceComponent) {
            m_actionPlaceComponent->setChecked(true);
        }
        statusBar()->showMessage(tr("已加载元件 %1，点击画布以放置").arg(name), 2000);
    });

    connect(m_layerManager, &LayerManagerWidget::visibleLayersChanged, m_canvas, &CanvasWidget::setVisibleLayers);
    connect(m_layerManager, &LayerManagerWidget::activeLayerChanged, m_canvas, &CanvasWidget::setActiveLayer);
    connect(m_layerManager, &LayerManagerWidget::groupsChanged, this, [&](const QVector<LayerGroup>& groups) {
        Footprint doc = m_canvas->footprint();
        doc.setLayerGroups(groups);
        m_canvas->setFootprint(doc);
        m_current = doc;
    });

    m_libraryPanel->setLibrary(&m_library);
}

void MainWindow::loadInitialFootprint() {
    QString error;
    auto list = m_library.items();
    if (!list.isEmpty()) {
        m_current = m_library.load(list.first().name, &error);
    }
    if (m_current.name().isEmpty()) {
        Footprint fp("DIP-8-300");
        for (int i = 0; i < 8; ++i) {
            const double y = (i < 4) ? 3.81 : -3.81;
            const double x = -3.81 + (i % 4) * 2.54;
            fp.addPad(Pad(i + 1, PadShape::Rect, QSizeF(1.6, 2.0), 0.8, {x, y}));
        }
        fp.addHole(MountHole(QPointF(-6, 0), 2.5));
        fp.addHole(MountHole(QPointF(6, 0), 2.5));
        fp.addText(TextLabel("DIP-8", QPointF(0, 6), 1.5, "Helvetica"));
        fp.addSilk(SilkLine({-5, 5}, {5, 5}, 0.15, Qt::white));
        fp.addSilk(SilkLine({5, 5}, {5, -5}, 0.15, Qt::white));
        fp.addSilk(SilkLine({5, -5}, {-5, -5}, 0.15, Qt::white));
        fp.addSilk(SilkLine({-5, -5}, {-5, 5}, 0.15, Qt::white));
        m_current = fp;
    }

    m_canvas->setFootprint(m_current);
    m_properties->loadFootprint(m_current);
    if (m_layerManager) {
        m_layerManager->setLayerGroups(m_current.layerGroups());
    }
    updateTitle();
}

void MainWindow::setStatus(const QString& text) {
    statusBar()->showMessage(text, 2000);
}

void MainWindow::updateTitle() {
    setWindowTitle(tr("PCB Footprint Studio - %1").arg(m_current.name()));
}
