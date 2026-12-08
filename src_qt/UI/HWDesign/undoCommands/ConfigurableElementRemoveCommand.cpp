#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ConfigurableElementRemoveCommand.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 28.08.2017
//
// Description:
// Undo remove command for configurable element values.
//-----------------------------------------------------------------------------

#include "ConfigurableElementRemoveCommand.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementRemoveCommand::ConfigurableElementRemoveCommand()
    //-----------------------------------------------------------------------------
    ConfigurableElementRemoveCommand::ConfigurableElementRemoveCommand(QString const& elementID, int itemRow,
        QString const& parentName,
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> > > configurableElements, QUndoCommand* parent):
    QObject(0),
    QUndoCommand(parent),
    parentName_(parentName),
    itemRow_(itemRow),
    configurableElements_(configurableElements),
    rowInConfigurableElements_(0),
    removedElement_(getRemovedConfigurableElement(elementID))
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementRemoveCommand::getRemovedConfigurableElement()
    //-----------------------------------------------------------------------------
    QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> ConfigurableElementRemoveCommand::getRemovedConfigurableElement(
        QString const& elementID)
    {
        foreach (QSharedPointer<AL_IPXACTModels::ConfigurableElementValue> element, *configurableElements_)
        {
            if (element->getReferenceId() == elementID)
            {
                return element;
            }
        }

        return QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementRemoveCommand::undo()
    //-----------------------------------------------------------------------------
    void ConfigurableElementRemoveCommand::undo()
    {
        if (removedElement_)
        {
            if (!configurableElements_->contains(removedElement_))
            {
                configurableElements_->insert(rowInConfigurableElements_, removedElement_);

                emit addConfigurableElement(
                    removedElement_->getReferenceId(), removedElement_->getConfigurableValue(), itemRow_);

                emit increaseReferencesInNewValue(removedElement_->getConfigurableValue());
            }
        }

        QUndoCommand::undo();
    }

    //-----------------------------------------------------------------------------
    // Function: ConfigurableElementRemoveCommand::redo()
    //-----------------------------------------------------------------------------
    void ConfigurableElementRemoveCommand::redo()
    {
        QUndoCommand::redo();

        if (removedElement_)
        {
            rowInConfigurableElements_ = configurableElements_->indexOf(removedElement_);

            if (configurableElements_->contains(removedElement_))
            {
                configurableElements_->removeOne(removedElement_);

                emit removeConfigurableElement(removedElement_->getReferenceId(), itemRow_);

                emit decreaseReferencesInOldValue(removedElement_->getConfigurableValue());
            }
        }
    }

}; // end of 'namespace AL_UI'