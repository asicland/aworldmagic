#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: WriteValueConstraintComboBox.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 28.04.2015
//
// Description:
// Combo box for the write value constraint of a field.
//-----------------------------------------------------------------------------

#include "WriteValueConstraintComboBox.h"



namespace AL_UI
{

//-----------------------------------------------------------------------------
// Function: WriteValueConstraintComboBox::WriteValueConstraintComboBox()
//-----------------------------------------------------------------------------
WriteValueConstraintComboBox::WriteValueConstraintComboBox(QSharedPointer<AL_IPXACTModels::WriteValueConstraint> writeConstraint,
    QWidget* parent):
QComboBox(parent),
writeConstraint_(writeConstraint)
{
    setEditable(false);

    addItem(tr("Write as read"));
    addItem(tr("Use enumerated values"));
    addItem(tr("Set minimum and maximum limits"));
    addItem(tr("No constraints"));

    if (writeConstraint)
    {
        setCurrentIndex(writeConstraint->getType());
    }

    connect(this, SIGNAL(activated(int)), this, SLOT(onIndexChanged(int)), Qt::UniqueConnection);
}

//-----------------------------------------------------------------------------
// Function: WriteValueConstraintComboBox::~WriteValueConstraintComboBox()
//-----------------------------------------------------------------------------
WriteValueConstraintComboBox::~WriteValueConstraintComboBox()
{

}

//-----------------------------------------------------------------------------
// Function: WriteValueConstraintComboBox::setWriteValueConstraint()
//-----------------------------------------------------------------------------
void WriteValueConstraintComboBox::setWriteValueConstraint(QSharedPointer<AL_IPXACTModels::WriteValueConstraint> constraint)
{
    writeConstraint_ = constraint;
}

//-----------------------------------------------------------------------------
// Function: WriteValueConstraintComboBox::onIndexChanged()
//-----------------------------------------------------------------------------
void WriteValueConstraintComboBox::onIndexChanged(int newIndex)
{
    if (writeConstraint_)
    {
        writeConstraint_->setType(static_cast<AL_IPXACTModels::WriteValueConstraint::Type>(newIndex));
    }
}

}; // end of 'namespace AL_UI'
