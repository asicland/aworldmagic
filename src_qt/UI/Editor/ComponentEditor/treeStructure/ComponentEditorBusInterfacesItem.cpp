#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorBusInterfacesItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 09.05.2012
//
// Description:
// The Bus interfaces-item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorBusInterfacesItem.h"
#include "ComponentEditorBusInterfaceItem.h"











#include <UI/Editor/ComponentEditor/busInterfaces/BusInterfacesEditor.h>

namespace AL_UI
{

    //-----
    // Function: componenteditorbusinterfacesitem::ComponentEditorBusInterfacesItem()
    // Changed: 18.10.2026 — Store referenceLibrary so AbsDef drops use the project library
    // from a project design component editor.
    //-----
ComponentEditorBusInterfacesItem::ComponentEditorBusInterfacesItem(
    AL_KactusAPI::BusInterfaceInterface* busInterface,
    AL_KactusAPI::PortMapInterface* portMapInterface, 
    ComponentEditorTreeModel* model, 
    AL_KactusAPI::LibraryInterface* libHandler,
    QSharedPointer<AL_IPXACTModels::Component> component, 
    QSharedPointer<ReferenceCounter> referenceCounter,
    QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder, 
    QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
    QSharedPointer<AL_KactusAPI::ExpressionParser> expressionParser, 
    ComponentEditorItem* parent, 
    QWidget* parentWnd,
    AL_KactusAPI::LibraryInterface* referenceLibrary):
    ComponentEditorItem(model, libHandler, component, parent),
    busifs_(component->getBusInterfaces()),
    parentWnd_(parentWnd),
    expressionParser_(expressionParser),
    
    validator_(nullptr),
    _PortMapValidator(nullptr),
    _ParameterValidator(nullptr),

    busInterface_(busInterface),
    portMapInterface_(portMapInterface),
    _ReferenceLibrary(referenceLibrary)
    {
        createBusInterfaceValidator();
        Q_ASSERT(validator_ != nullptr);
        Q_ASSERT(_PortMapValidator != nullptr);
        Q_ASSERT(_ParameterValidator != nullptr);

        setParameterFinder(parameterFinder);
        setExpressionFormatter(expressionFormatter);
        setReferenceCounter(referenceCounter);

        foreach (QSharedPointer<AL_IPXACTModels::BusInterface> busif, *busifs_)
        {
            QSharedPointer<ComponentEditorBusInterfaceItem> busifItem(
                new ComponentEditorBusInterfaceItem(
                    busif, 
                    model, 
                    libHandler, 
                    component, 
                    referenceCounter_, 
                    parameterFinder_, 
                    expressionFormatter_,
                    expressionParser_, 
                    validator_, 
                    busInterface_, 
                    portMapInterface_, 
                    this, 
                    parentWnd));

            connect(busifItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
                this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

            childItems_.append(busifItem);
        }
    }

    ComponentEditorBusInterfacesItem::~ComponentEditorBusInterfacesItem()
    {
        validator_ = nullptr;
        _PortMapValidator = nullptr;
        _ParameterValidator = nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::createBusInterfaceValidator()
    //-----------------------------------------------------------------------------
    void ComponentEditorBusInterfacesItem::createBusInterfaceValidator()
    {
        _PortMapValidator = QSharedPointer<AL_KactusAPI::Validator::PortMapValidator>(
            new AL_KactusAPI::Validator::PortMapValidator(expressionParser_, component_->getPorts(), libHandler_));

        _ParameterValidator = QSharedPointer<AL_KactusAPI::Validator::ParameterValidator>(
            new AL_KactusAPI::Validator::ParameterValidator(expressionParser_, component_->getChoices()));

        validator_ = QSharedPointer<AL_KactusAPI::Validator::BusInterfaceValidator>(new AL_KactusAPI::Validator::BusInterfaceValidator(expressionParser_,
            component_->getChoices(), component_->getViews(), component_->getPorts(), component_->getAddressSpaces(),
            component_->getMemoryMaps(), component_->getBusInterfaces(), component_->getFileSets(),
            component_->getRemapStates(), _PortMapValidator, _ParameterValidator, libHandler_));
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::getFont()
    //-----------------------------------------------------------------------------
    QFont ComponentEditorBusInterfacesItem::getFont() const
    {
        QFont font(ComponentEditorItem::getFont());
        font.setBold(component_->hasInterfaces());
        return font;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorBusInterfacesItem::text() const
    {
        return tr("Bus interfaces");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorBusInterfacesItem::editor()
    {
        if (!editor_)
        {
            // Changed: 18.10.2026 — Pass the drop reference library. Null uses the item library handler.
            editor_ = new BusInterfacesEditor(libHandler_, component_, busInterface_, parameterFinder_, nullptr, _ReferenceLibrary);
            editor_->setProtection(locked_);
        // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
        connect(editor_, &ItemEditor::signalContentChanged, this, &ComponentEditorBusInterfacesItem::slotEditorChanged, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildAdded, this, &ComponentEditorBusInterfacesItem::slotAddChild, Qt::UniqueConnection);
            // Changed: 14.10.2026 — Pointer-to-member connect for the renamed AWM signal.
            connect(editor_, &ItemEditor::signalChildRemoved, this, &ComponentEditorBusInterfacesItem::slotRemoveChild, Qt::UniqueConnection);
            connect(editor_, SIGNAL(childMoved(int, int)), this, SLOT(onMoveChild(int, int)), Qt::UniqueConnection);

            connectItemEditorToReferenceCounter();
        }
        return editor_;
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorBusInterfacesItem::getTooltip() const
    {
        return tr("Contains the bus interfaces specified for a component");
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::createChild()
    //-----------------------------------------------------------------------------
    void ComponentEditorBusInterfacesItem::createChild(int index)
    {
#ifdef __AL_AWM_MODIFY__
        if (busifs_->count() <= index) {
            return;
        }
#endif

        QSharedPointer<ComponentEditorBusInterfaceItem> busifItem(new ComponentEditorBusInterfaceItem(
            busifs_->at(index), model_, libHandler_, component_, referenceCounter_, parameterFinder_,
            expressionFormatter_, expressionParser_, validator_, busInterface_, portMapInterface_, this, parentWnd_));
        busifItem->setLocked(locked_);

        connect(busifItem.data(), SIGNAL(openReferenceTree(QString const&, QString const&)),
            this, SIGNAL(openReferenceTree(QString const&, QString const&)), Qt::UniqueConnection);

        childItems_.insert(index, busifItem);
    }

    //-----------------------------------------------------------------------------
    // Function: componenteditorbusinterfacesitem::createChild()
    //-----------------------------------------------------------------------------
    QSharedPointer<ComponentEditorItem> ComponentEditorBusInterfacesItem::getBusInterfaceItem(
    QString const& interfaceName) const
    {
        foreach (const QSharedPointer<ComponentEditorItem> child, childItems_)
        {		
            // if the bus interface name matches the searched interface name
            if (child->text() == interfaceName)
            {
                return child;
            }
        }

        // if child was not found
        return QSharedPointer<ComponentEditorItem>();
    }

}; // end of 'namespace AL_UI'
