#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: QualifierEditor.cpp
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Description:
// Compile-only stub editor for abstraction definition qualifiers (Ex2).
//-----------------------------------------------------------------------------

#include "QualifierEditor.h"

namespace AL_UI_ABSDEF_EDITOR
{

//-----
// Function: QualifierEditor::QualifierEditor()
// Date: 04.09.2026
// Stub without Document::Revision; icons omitted (AWM paths differ from Kactus2).
//-----
QualifierEditor::QualifierEditor(QWidget* parent) :
    QFrame(parent),
    qualifierLayout_(new QVBoxLayout())
{
    setFrameStyle(QFrame::StyledPanel);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_NoMousePropagation);
    setAutoFillBackground(true);

    setupLayout();
}

//-----
// Function: QualifierEditor::setupEditor()
// Date: 04.09.2026
//-----
void QualifierEditor::setupEditor(QStringList const& qualifierOptions)
{
    for (auto const& qualifier : qualifierOptions)
    {
        if (qualifierBoxes_.contains(qualifier))
        {
            continue;
        }

        QCheckBox* qualifierBox = new QCheckBox(qualifier, this);
        qualifierBoxes_.insert(qualifier, qualifierBox);
        qualifierLayout_->addWidget(qualifierBox);
    }
}

//-----
// Function: QualifierEditor::setupEditorData()
// Date: 04.09.2026
//-----
void QualifierEditor::setupEditorData(QStringList const& activeQualifiers, QMap<QString, QString> const& attributes)
{
    attributes_ = attributes;

    for (auto it = qualifierBoxes_.cbegin(); it != qualifierBoxes_.cend(); ++it)
    {
        it.value()->setChecked(activeQualifiers.contains(it.key()));
    }
}

//-----
// Function: QualifierEditor::hideAllAttributes()
// Date: 04.09.2026
//-----
void QualifierEditor::hideAllAttributes()
{
    // No-op: AWM Qualifier model has no Std22 attribute editors.
}

//-----
// Function: QualifierEditor::getQualifierData()
// Date: 04.09.2026
//-----
QualifierData QualifierEditor::getQualifierData() const
{
    QualifierData data;
    data.attributes_ = attributes_;

    for (auto it = qualifierBoxes_.cbegin(); it != qualifierBoxes_.cend(); ++it)
    {
        if (it.value()->isChecked())
        {
            data.activeQualifiers_.append(it.key());
        }
    }

    return data;
}

//-----
// Function: QualifierEditor::setupLayout()
// Date: 04.09.2026
//-----
void QualifierEditor::setupLayout()
{
    QVBoxLayout* topLayout = new QVBoxLayout(this);
    topLayout->setContentsMargins(4, 4, 4, 4);
    topLayout->addLayout(qualifierLayout_);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* acceptButton = new QPushButton(tr("OK"), this);
    QPushButton* cancelButton = new QPushButton(tr("Cancel"), this);
    buttonLayout->addStretch(1);
    buttonLayout->addWidget(acceptButton);
    buttonLayout->addWidget(cancelButton);
    topLayout->addLayout(buttonLayout);

    connect(acceptButton, SIGNAL(clicked()), this, SIGNAL(finishEditing()), Qt::UniqueConnection);
    connect(cancelButton, SIGNAL(clicked()), this, SIGNAL(cancelEditing()), Qt::UniqueConnection);
}

} // namespace AL_UI_ABSDEF_EDITOR
