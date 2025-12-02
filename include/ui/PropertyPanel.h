#pragma once

#include <QVariantMap>
#include <QWidget>

#include "core/Footprint.h"

class QStackedWidget;
class QDoubleSpinBox;
class QSpinBox;
class QLineEdit;
class QComboBox;
class QCheckBox;

class PropertyPanel : public QWidget {
    Q_OBJECT
public:
    explicit PropertyPanel(QWidget* parent = nullptr);

    void clear();

signals:
    void footprintModified(const Footprint& fp);

public slots:
    void loadFootprint(const Footprint& fp);
    void loadSelection(const QVariantMap& payload);

private:
    void setupEmptyPage();
    void setupPadPage();
    void setupTextPage();
    void setupPinPage();
    void setupHolePage();
    void setupShapePage();

    void applyPadChanges();
    void applyTextChanges();
    void applyPinChanges();
    void applyHoleChanges();
    void applyShapeChanges();

    Footprint m_fp;
    QVariantMap m_currentSelection;

    QStackedWidget* m_stack{nullptr};

    // Pad page widgets
    QSpinBox* m_padNumber{nullptr};
    QDoubleSpinBox* m_padX{nullptr};
    QDoubleSpinBox* m_padY{nullptr};
    QDoubleSpinBox* m_padW{nullptr};
    QDoubleSpinBox* m_padH{nullptr};
    QDoubleSpinBox* m_padDrill{nullptr};
    QDoubleSpinBox* m_padClearance{nullptr};
    QDoubleSpinBox* m_padMask{nullptr};
    QCheckBox* m_padPlated{nullptr};
    QComboBox* m_padLayer{nullptr};

    // Text page widgets
    QLineEdit* m_textContent{nullptr};
    QDoubleSpinBox* m_textX{nullptr};
    QDoubleSpinBox* m_textY{nullptr};
    QDoubleSpinBox* m_textSize{nullptr};

    // Pin page widgets
    QSpinBox* m_pinNumber{nullptr};
    QDoubleSpinBox* m_pinX{nullptr};
    QDoubleSpinBox* m_pinY{nullptr};
    QDoubleSpinBox* m_pinDiameter{nullptr};
    QDoubleSpinBox* m_pinClearance{nullptr};
    QDoubleSpinBox* m_pinMask{nullptr};
    QCheckBox* m_pinThrough{nullptr};
    QLineEdit* m_pinFunction{nullptr};
    QComboBox* m_pinLayer{nullptr};

    // Hole page widgets
    QDoubleSpinBox* m_holeX{nullptr};
    QDoubleSpinBox* m_holeY{nullptr};
    QDoubleSpinBox* m_holeDrill{nullptr};
    QDoubleSpinBox* m_holeClearance{nullptr};
    QDoubleSpinBox* m_holeAnnular{nullptr};
    QCheckBox* m_holePlated{nullptr};
    QLineEdit* m_holeNote{nullptr};

    // Shape page widgets
    QComboBox* m_shapeType{nullptr};
    QDoubleSpinBox* m_shapeStartX{nullptr};
    QDoubleSpinBox* m_shapeStartY{nullptr};
    QDoubleSpinBox* m_shapeEndX{nullptr};
    QDoubleSpinBox* m_shapeEndY{nullptr};
    QDoubleSpinBox* m_shapeLineWidth{nullptr};
    QDoubleSpinBox* m_shapeWidth{nullptr};
    QDoubleSpinBox* m_shapeHeight{nullptr};
    QLineEdit* m_shapeColor{nullptr};
};
