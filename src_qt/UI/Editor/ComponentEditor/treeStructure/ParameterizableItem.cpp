#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ParameterizableItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 06.10.2017
//
// Description:
// Component editor item for handling parameter signals.
//-----------------------------------------------------------------------------

#include "ParameterizableItem.h"



#include <UI/Editor/ComponentEditor/ItemEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ParameterizableItem::ParameterizableItem()
    //-----------------------------------------------------------------------------
    ParameterizableItem::ParameterizableItem(ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler,
        QSharedPointer<AL_IPXACTModels::Component> component, ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterizableItem::ParameterizableItem()
    //-----------------------------------------------------------------------------
    ParameterizableItem::ParameterizableItem(AL_KactusAPI::LibraryInterface* libHandler, QSharedPointer<AL_IPXACTModels::Component> component,
        ComponentEditorTreeModel* parent):
    ComponentEditorItem(libHandler, component, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterizableItem::~ParameterizableItem()
    //-----------------------------------------------------------------------------
    ParameterizableItem::~ParameterizableItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ParameterizableItem::connectItemEditorToReferenceCounter()
    //-----------------------------------------------------------------------------
    void ParameterizableItem::connectItemEditorToReferenceCounter()
    {
        ComponentEditorItem::connectItemEditorToReferenceCounter();

        void recalculateReferencesToParameters(std::vector<std::string> const& parameterList);

        connect(editor_,
            SIGNAL(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            referenceCounter_.data(),
            SLOT(recalculateReferencesToParameters(QVector<QString> const&, AL_KactusAPI::AbstractParameterInterface*)),
            Qt::UniqueConnection);
    }

    //-----------------------------------------------------------------------------
    // Function: ParameterizableItem::connectReferenceTree()
    //-----------------------------------------------------------------------------
    void ParameterizableItem::connectReferenceTree()
    {
        connect(editor_, SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);
    }

}; // end of 'namespace AL_UI'
