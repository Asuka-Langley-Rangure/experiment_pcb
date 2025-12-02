#include "ui/PropertyPanel.h"

#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <algorithm>

PropertyPanel::PropertyPanel(QWidget* parent)
    : QWidget(parent)
    , m_stack(new QStackedWidget(this)) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);

    setupEmptyPage();
    setupPadPage();
    setupTextPage();
    setupPinPage();
    setupHolePage();
    setupShapePage();
    layout->addWidget(m_stack);
    clear();
}

void PropertyPanel::setupEmptyPage() {
    auto placeholder = new QWidget(this);
    auto layout = new QVBoxLayout(placeholder);
    layout->addStretch();
    m_stack->addWidget(placeholder);
}

void PropertyPanel::setupPadPage() {
    auto page = new QWidget(this);
    auto form = new QFormLayout(page);

    m_padNumber = new QSpinBox(page);
    m_padNumber->setRange(1, 999);
    m_padX = new QDoubleSpinBox(page);
    m_padX->setRange(-1000, 1000);
    m_padX->setDecimals(3);
    m_padY = new QDoubleSpinBox(page);
    m_padY->setRange(-1000, 1000);
    m_padY->setDecimals(3);
    m_padW = new QDoubleSpinBox(page);
    m_padW->setRange(0.1, 100);
    m_padH = new QDoubleSpinBox(page);
    m_padH->setRange(0.1, 100);
    m_padDrill = new QDoubleSpinBox(page);
    m_padDrill->setRange(0.1, 10);
    m_padClearance = new QDoubleSpinBox(page);
    m_padClearance->setRange(0.0, 5.0);
    m_padClearance->setDecimals(3);
    m_padMask = new QDoubleSpinBox(page);
    m_padMask->setRange(-1.0, 5.0);
    m_padMask->setDecimals(3);
    m_padPlated = new QCheckBox(tr("贯通电镀"), page);
    m_padLayer = new QComboBox(page);
    m_padLayer->addItems({QStringLiteral("Top"), QStringLiteral("Bottom")});

    form->addRow(tr("编号"), m_padNumber);
    form->addRow(tr("X(mm)"), m_padX);
    form->addRow(tr("Y(mm)"), m_padY);
    form->addRow(tr("宽(mm)"), m_padW);
    form->addRow(tr("高(mm)"), m_padH);
    form->addRow(tr("孔径(mm)"), m_padDrill);
    form->addRow(tr("安全间距(mm)"), m_padClearance);
    form->addRow(tr("阻焊扩展(mm)"), m_padMask);
    form->addRow(tr("电镀"), m_padPlated);
    form->addRow(tr("所在层"), m_padLayer);

    connect(m_padNumber, &QSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padW, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padH, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padDrill, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padClearance, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padMask, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPadChanges);
    connect(m_padPlated, &QCheckBox::toggled, this, &PropertyPanel::applyPadChanges);
    connect(m_padLayer, &QComboBox::currentTextChanged, this, &PropertyPanel::applyPadChanges);

    m_stack->addWidget(page);
}

void PropertyPanel::setupTextPage() {
    auto page = new QWidget(this);
    auto form = new QFormLayout(page);

    m_textContent = new QLineEdit(page);
    m_textX = new QDoubleSpinBox(page);
    m_textX->setRange(-1000, 1000);
    m_textY = new QDoubleSpinBox(page);
    m_textY->setRange(-1000, 1000);
    m_textSize = new QDoubleSpinBox(page);
    m_textSize->setRange(0.1, 20);

    form->addRow(tr("内容"), m_textContent);
    form->addRow(tr("X(mm)"), m_textX);
    form->addRow(tr("Y(mm)"), m_textY);
    form->addRow(tr("字体大小"), m_textSize);

    connect(m_textContent, &QLineEdit::textEdited, this, [&](const QString&) { applyTextChanges(); });
    connect(m_textX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyTextChanges);
    connect(m_textY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyTextChanges);
    connect(m_textSize, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyTextChanges);

    m_stack->addWidget(page);
}

void PropertyPanel::setupPinPage() {
    auto page = new QWidget(this);
    auto form = new QFormLayout(page);

    m_pinNumber = new QSpinBox(page);
    m_pinNumber->setRange(1, 999);
    m_pinX = new QDoubleSpinBox(page);
    m_pinX->setRange(-1000, 1000);
    m_pinX->setDecimals(3);
    m_pinY = new QDoubleSpinBox(page);
    m_pinY->setRange(-1000, 1000);
    m_pinY->setDecimals(3);
    m_pinDiameter = new QDoubleSpinBox(page);
    m_pinDiameter->setRange(0.1, 10);
    m_pinDiameter->setDecimals(3);
    m_pinClearance = new QDoubleSpinBox(page);
    m_pinClearance->setRange(0.0, 5.0);
    m_pinClearance->setDecimals(3);
    m_pinMask = new QDoubleSpinBox(page);
    m_pinMask->setRange(-1.0, 5.0);
    m_pinMask->setDecimals(3);
    m_pinThrough = new QCheckBox(tr("过孔"), page);
    m_pinFunction = new QLineEdit(page);
    m_pinLayer = new QComboBox(page);
    m_pinLayer->addItems({QStringLiteral("Top"), QStringLiteral("Bottom")});

    form->addRow(tr("编号"), m_pinNumber);
    form->addRow(tr("X(mm)"), m_pinX);
    form->addRow(tr("Y(mm)"), m_pinY);
    form->addRow(tr("直径(mm)"), m_pinDiameter);
    form->addRow(tr("安全间距(mm)"), m_pinClearance);
    form->addRow(tr("阻焊扩展(mm)"), m_pinMask);
    form->addRow(tr("是否过孔"), m_pinThrough);
    form->addRow(tr("功能"), m_pinFunction);
    form->addRow(tr("所在层"), m_pinLayer);

    connect(m_pinNumber, &QSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinDiameter, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinClearance, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinMask, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinThrough, &QCheckBox::toggled, this, &PropertyPanel::applyPinChanges);
    connect(m_pinFunction, &QLineEdit::textChanged, this, &PropertyPanel::applyPinChanges);
    connect(m_pinLayer, &QComboBox::currentTextChanged, this, &PropertyPanel::applyPinChanges);

    m_stack->addWidget(page);
}

void PropertyPanel::setupHolePage() {
    auto page = new QWidget(this);
    auto form = new QFormLayout(page);

    m_holeX = new QDoubleSpinBox(page);
    m_holeX->setRange(-1000, 1000);
    m_holeX->setDecimals(3);
    m_holeY = new QDoubleSpinBox(page);
    m_holeY->setRange(-1000, 1000);
    m_holeY->setDecimals(3);
    m_holeDrill = new QDoubleSpinBox(page);
    m_holeDrill->setRange(0.5, 10);
    m_holeDrill->setDecimals(3);
    m_holeClearance = new QDoubleSpinBox(page);
    m_holeClearance->setRange(0.0, 5.0);
    m_holeClearance->setDecimals(3);
    m_holeAnnular = new QDoubleSpinBox(page);
    m_holeAnnular->setRange(0.0, 5.0);
    m_holeAnnular->setDecimals(3);
    m_holePlated = new QCheckBox(tr("贯通电镀"), page);
    m_holeNote = new QLineEdit(page);

    form->addRow(tr("X(mm)"), m_holeX);
    form->addRow(tr("Y(mm)"), m_holeY);
    form->addRow(tr("钻孔(mm)"), m_holeDrill);
    form->addRow(tr("安全间距(mm)"), m_holeClearance);
    form->addRow(tr("环宽(mm)"), m_holeAnnular);
    form->addRow(tr("电镀"), m_holePlated);
    form->addRow(tr("备注"), m_holeNote);

    connect(m_holeX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyHoleChanges);
    connect(m_holeY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyHoleChanges);
    connect(m_holeDrill, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyHoleChanges);
    connect(m_holeClearance, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyHoleChanges);
    connect(m_holeAnnular, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyHoleChanges);
    connect(m_holePlated, &QCheckBox::toggled, this, &PropertyPanel::applyHoleChanges);
    connect(m_holeNote, &QLineEdit::textChanged, this, &PropertyPanel::applyHoleChanges);

    m_stack->addWidget(page);
}

void PropertyPanel::setupShapePage() {
    auto page = new QWidget(this);
    auto form = new QFormLayout(page);

    m_shapeType = new QComboBox(page);
    m_shapeType->addItems({tr("线段"), tr("矩形"), tr("圆形")});
    m_shapeType->setEnabled(false);
    m_shapeStartX = new QDoubleSpinBox(page);
    m_shapeStartX->setRange(-1000, 1000);
    m_shapeStartX->setDecimals(3);
    m_shapeStartY = new QDoubleSpinBox(page);
    m_shapeStartY->setRange(-1000, 1000);
    m_shapeStartY->setDecimals(3);
    m_shapeEndX = new QDoubleSpinBox(page);
    m_shapeEndX->setRange(-1000, 1000);
    m_shapeEndX->setDecimals(3);
    m_shapeEndY = new QDoubleSpinBox(page);
    m_shapeEndY->setRange(-1000, 1000);
    m_shapeEndY->setDecimals(3);
    m_shapeLineWidth = new QDoubleSpinBox(page);
    m_shapeLineWidth->setRange(0.01, 5.0);
    m_shapeLineWidth->setDecimals(3);
    m_shapeWidth = new QDoubleSpinBox(page);
    m_shapeWidth->setRange(0.01, 1000.0);
    m_shapeWidth->setDecimals(3);
    m_shapeHeight = new QDoubleSpinBox(page);
    m_shapeHeight->setRange(0.01, 1000.0);
    m_shapeHeight->setDecimals(3);
    m_shapeColor = new QLineEdit(page);
    m_shapeColor->setPlaceholderText("#RRGGBB");

    form->addRow(tr("类型"), m_shapeType);
    form->addRow(tr("起点X(mm)"), m_shapeStartX);
    form->addRow(tr("起点Y(mm)"), m_shapeStartY);
    form->addRow(tr("终点X(mm)"), m_shapeEndX);
    form->addRow(tr("终点Y(mm)"), m_shapeEndY);
    form->addRow(tr("宽度(mm)"), m_shapeWidth);
    form->addRow(tr("高度(mm)"), m_shapeHeight);
    form->addRow(tr("线宽(mm)"), m_shapeLineWidth);
    form->addRow(tr("颜色"), m_shapeColor);

    connect(m_shapeStartX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeStartY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeEndX, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeEndY, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeWidth, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeHeight, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeLineWidth, &QDoubleSpinBox::valueChanged, this, &PropertyPanel::applyShapeChanges);
    connect(m_shapeColor, &QLineEdit::textChanged, this, &PropertyPanel::applyShapeChanges);

    m_stack->addWidget(page);
}

void PropertyPanel::clear() {
    m_stack->setCurrentIndex(0);
    m_currentSelection.clear();
}

void PropertyPanel::loadFootprint(const Footprint& fp) {
    m_fp = fp;
}

void PropertyPanel::loadSelection(const QVariantMap& payload) {
    m_currentSelection = payload;
    if (!payload.contains("type")) {
        clear();
        return;
    }

    const auto type = payload.value("type").toString();
    const int index = payload.value("index").toInt();

    if (type == "pad" && index >= 0 && index < m_fp.pads().size()) {
        const auto pad = m_fp.pads().at(index);
        m_stack->setCurrentIndex(1);
        m_padNumber->blockSignals(true);
        m_padX->blockSignals(true);
        m_padY->blockSignals(true);
        m_padW->blockSignals(true);
        m_padH->blockSignals(true);
        m_padDrill->blockSignals(true);
        m_padClearance->blockSignals(true);
        m_padMask->blockSignals(true);
        m_padPlated->blockSignals(true);
        m_padLayer->blockSignals(true);
        m_padNumber->setValue(pad.number());
        m_padX->setValue(pad.position().x());
        m_padY->setValue(pad.position().y());
        m_padW->setValue(pad.size().width());
        m_padH->setValue(pad.size().height());
        m_padDrill->setValue(pad.drill());
        m_padClearance->setValue(pad.clearance());
        m_padMask->setValue(pad.maskExpansion());
        m_padPlated->setChecked(pad.plated());
        const int layerIndex = m_padLayer->findText(pad.layer());
        m_padLayer->setCurrentIndex(layerIndex == -1 ? 0 : layerIndex);
        m_padNumber->blockSignals(false);
        m_padX->blockSignals(false);
        m_padY->blockSignals(false);
        m_padW->blockSignals(false);
        m_padH->blockSignals(false);
        m_padDrill->blockSignals(false);
        m_padClearance->blockSignals(false);
        m_padMask->blockSignals(false);
        m_padPlated->blockSignals(false);
        m_padLayer->blockSignals(false);
    } else if (type == "text" && index >= 0 && index < m_fp.texts().size()) {
        const auto text = m_fp.texts().at(index);
        m_stack->setCurrentIndex(2);
        m_textContent->blockSignals(true);
        m_textX->blockSignals(true);
        m_textY->blockSignals(true);
        m_textSize->blockSignals(true);
        m_textContent->setText(text.text());
        m_textX->setValue(text.position().x());
        m_textY->setValue(text.position().y());
        m_textSize->setValue(text.size());
        m_textContent->blockSignals(false);
        m_textX->blockSignals(false);
        m_textY->blockSignals(false);
        m_textSize->blockSignals(false);
    } else if (type == "pin" && index >= 0 && index < m_fp.pins().size()) {
        const auto pin = m_fp.pins().at(index);
        m_stack->setCurrentIndex(3);
        m_pinNumber->blockSignals(true);
        m_pinX->blockSignals(true);
        m_pinY->blockSignals(true);
        m_pinDiameter->blockSignals(true);
        m_pinClearance->blockSignals(true);
        m_pinMask->blockSignals(true);
        m_pinThrough->blockSignals(true);
        m_pinFunction->blockSignals(true);
        m_pinLayer->blockSignals(true);
        m_pinNumber->setValue(pin.number());
        m_pinX->setValue(pin.position().x());
        m_pinY->setValue(pin.position().y());
        m_pinDiameter->setValue(pin.diameter());
        m_pinClearance->setValue(pin.clearance());
        m_pinMask->setValue(pin.maskExpansion());
        m_pinThrough->setChecked(pin.throughHole());
        m_pinFunction->setText(pin.function());
        const int layerIndex = m_pinLayer->findText(pin.layer());
        m_pinLayer->setCurrentIndex(layerIndex == -1 ? 0 : layerIndex);
        m_pinNumber->blockSignals(false);
        m_pinX->blockSignals(false);
        m_pinY->blockSignals(false);
        m_pinDiameter->blockSignals(false);
        m_pinClearance->blockSignals(false);
        m_pinMask->blockSignals(false);
        m_pinThrough->blockSignals(false);
        m_pinFunction->blockSignals(false);
        m_pinLayer->blockSignals(false);
    } else if (type == "hole" && index >= 0 && index < m_fp.holes().size()) {
        const auto hole = m_fp.holes().at(index);
        m_stack->setCurrentIndex(4);
        m_holeX->blockSignals(true);
        m_holeY->blockSignals(true);
        m_holeDrill->blockSignals(true);
        m_holeClearance->blockSignals(true);
        m_holeAnnular->blockSignals(true);
        m_holePlated->blockSignals(true);
        m_holeNote->blockSignals(true);
        m_holeX->setValue(hole.position().x());
        m_holeY->setValue(hole.position().y());
        m_holeDrill->setValue(hole.drill());
        m_holeClearance->setValue(hole.clearance());
        m_holeAnnular->setValue(hole.annularRing());
        m_holePlated->setChecked(hole.plated());
        m_holeNote->setText(hole.note());
        m_holeX->blockSignals(false);
        m_holeY->blockSignals(false);
        m_holeDrill->blockSignals(false);
        m_holeClearance->blockSignals(false);
        m_holeAnnular->blockSignals(false);
        m_holePlated->blockSignals(false);
        m_holeNote->blockSignals(false);
    } else if (type == "shape" && index >= 0 && index < m_fp.shapes().size()) {
        const auto shape = m_fp.shapes().at(index);
        m_stack->setCurrentIndex(5);
        m_shapeStartX->blockSignals(true);
        m_shapeStartY->blockSignals(true);
        m_shapeEndX->blockSignals(true);
        m_shapeEndY->blockSignals(true);
        m_shapeWidth->blockSignals(true);
        m_shapeHeight->blockSignals(true);
        m_shapeLineWidth->blockSignals(true);
        m_shapeColor->blockSignals(true);
        m_shapeType->setCurrentIndex(static_cast<int>(shape.type()));
        m_shapeStartX->setValue(shape.start().x());
        m_shapeStartY->setValue(shape.start().y());
        m_shapeEndX->setValue(shape.end().x());
        m_shapeEndY->setValue(shape.end().y());
        m_shapeWidth->setValue(shape.rect().width());
        m_shapeHeight->setValue(shape.rect().height());
        m_shapeLineWidth->setValue(shape.lineWidth());
        m_shapeColor->setText(shape.color().name(QColor::HexRgb));
        m_shapeWidth->setEnabled(shape.type() != GraphicShapeType::Line);
        m_shapeHeight->setEnabled(shape.type() == GraphicShapeType::Rectangle);
        m_shapeStartX->blockSignals(false);
        m_shapeStartY->blockSignals(false);
        m_shapeEndX->blockSignals(false);
        m_shapeEndY->blockSignals(false);
        m_shapeWidth->blockSignals(false);
        m_shapeHeight->blockSignals(false);
        m_shapeLineWidth->blockSignals(false);
        m_shapeColor->blockSignals(false);
    } else {
        clear();
    }
}

void PropertyPanel::applyPadChanges() {
    if (m_currentSelection.value("type").toString() != "pad") return;
    const int index = m_currentSelection.value("index").toInt();
    if (index < 0 || index >= m_fp.pads().size()) return;
    auto& pad = m_fp.pads()[index];
    pad.setNumber(m_padNumber->value());
    pad.setPosition({m_padX->value(), m_padY->value()});
    pad.setSize({m_padW->value(), m_padH->value()});
    pad.setDrill(m_padDrill->value());
    pad.setClearance(m_padClearance->value());
    pad.setMaskExpansion(m_padMask->value());
    pad.setPlated(m_padPlated->isChecked());
    pad.setLayer(m_padLayer->currentText());
    emit footprintModified(m_fp);
    loadSelection(m_currentSelection);
}

void PropertyPanel::applyTextChanges() {
    if (m_currentSelection.value("type").toString() != "text") return;
    const int index = m_currentSelection.value("index").toInt();
    if (index < 0 || index >= m_fp.texts().size()) return;
    auto& text = m_fp.texts()[index];
    text.setText(m_textContent->text());
    text.setPosition({m_textX->value(), m_textY->value()});
    text.setSize(m_textSize->value());
    emit footprintModified(m_fp);
    loadSelection(m_currentSelection);
}

void PropertyPanel::applyPinChanges() {
    if (m_currentSelection.value("type").toString() != "pin") return;
    const int index = m_currentSelection.value("index").toInt();
    if (index < 0 || index >= m_fp.pins().size()) return;
    auto& pin = m_fp.pins()[index];
    pin.setNumber(m_pinNumber->value());
    pin.setPosition({m_pinX->value(), m_pinY->value()});
    pin.setDiameter(m_pinDiameter->value());
    pin.setClearance(m_pinClearance->value());
    pin.setMaskExpansion(m_pinMask->value());
    pin.setThroughHole(m_pinThrough->isChecked());
    pin.setFunction(m_pinFunction->text());
    pin.setLayer(m_pinLayer->currentText());
    emit footprintModified(m_fp);
    loadSelection(m_currentSelection);
}

void PropertyPanel::applyHoleChanges() {
    if (m_currentSelection.value("type").toString() != "hole") return;
    const int index = m_currentSelection.value("index").toInt();
    if (index < 0 || index >= m_fp.holes().size()) return;
    auto& hole = m_fp.holes()[index];
    hole.setPosition({m_holeX->value(), m_holeY->value()});
    hole.setDrill(m_holeDrill->value());
    hole.setClearance(m_holeClearance->value());
    hole.setAnnularRing(m_holeAnnular->value());
    hole.setPlated(m_holePlated->isChecked());
    hole.setNote(m_holeNote->text());
    emit footprintModified(m_fp);
    loadSelection(m_currentSelection);
}

void PropertyPanel::applyShapeChanges() {
    if (m_currentSelection.value("type").toString() != "shape") return;
    const int index = m_currentSelection.value("index").toInt();
    if (index < 0 || index >= m_fp.shapes().size()) return;
    auto& shape = m_fp.shapes()[index];
    shape.setLineWidth(m_shapeLineWidth->value());
    QColor color(m_shapeColor->text());
    if (!color.isValid()) {
        color = Qt::white;
    }
    shape.setColor(color);
    if (shape.type() == GraphicShapeType::Line) {
        QPointF start{m_shapeStartX->value(), m_shapeStartY->value()};
        QPointF end{m_shapeEndX->value(), m_shapeEndY->value()};
        shape.setStart(start);
        shape.setEnd(end);
        shape.setRect(QRectF(start, end).normalized());
    } else {
        double width = std::max(0.01, m_shapeWidth->value());
        double height = shape.type() == GraphicShapeType::Circle
                            ? std::max(0.01, m_shapeWidth->value())
                            : std::max(0.01, m_shapeHeight->value());
        QRectF rect(QPointF(m_shapeStartX->value(), m_shapeStartY->value()),
                    QSizeF(width, height));
        shape.setRect(rect);
        shape.setStart(rect.topLeft());
        shape.setEnd(rect.bottomRight());
    }
    emit footprintModified(m_fp);
    loadSelection(m_currentSelection);
}

