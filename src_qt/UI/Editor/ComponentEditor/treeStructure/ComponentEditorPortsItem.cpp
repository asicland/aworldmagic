#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorPortsItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Ports-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorPortsItem.h"







#include <UI/Editor/ComponentEditor/ports/PortsEditor.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::ComponentEditorPortsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorPortsItem::ComponentEditorPortsItem(ComponentEditorTreeModel* model, AL_KactusAPI::LibraryInterface* libHandler,
    QSharedPointer<AL_IPXACTModels::Component> component, QSharedPointer<ReferenceCounter> refCounter,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, AL_KactusAPI::BusInterfaceInterface* busInterface,
    ComponentEditorItem* parent):
    ComponentEditorItem(model, libHandler, component, parent),
    portValidator_(new AL_KactusAPI::Validator::PortValidator(expressionParser, component->getViews())),
    busInterface_(busInterface)
    {
        setReferenceCounter(refCounter);
        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::~ComponentEditorPortsItem()
    //-----------------------------------------------------------------------------
    ComponentEditorPortsItem::~ComponentEditorPortsItem()
    {
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorPortsItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(component_->hasPorts());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::text()
    // Changed: 09.09.2026 — Navigation tree label "Ports" -> "Physical Ports"
    // (component ports vs bus-interface logical ports; UI label only).
    //-----------------------------------------------------------------------------
    QString ComponentEditorPortsItem::text() const
    {
        return tr("Physical Ports");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorPortsItem::isValid() const
    {
        QStringList portNames;
        foreach (QSharedPointer<AL_IPXACTModels::Port> port, *component_->getPorts()) 
        {
            if (portNames.contains(port->name()) || !portValidator_->validate(port))
            {
                return false;
            }

            portNames.append(port->name());
        }

        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorPortsItem::editor()
    {
        if (!editor_)
        {
            editor_ = new PortsEditor(
                component_, libHandler_, parameterFinder_, expressionFormatter_, portValidator_, busInterface_);
            editor_->setProtection(locked_);

        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorPortsItem::slotEditorChanged, Qt::UniqueConnection);
            connect(editor_, SIGNAL(createInterface()), 
                this, SIGNAL(createInterface()), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
            connectItemEditorToVendorExtensionsEditor();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorPortsItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorPortsItem::getTooltip() const
    {
        return tr("Contains the external ports of the component");
    }

}; // end of 'namespace AL_UI'
