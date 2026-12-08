#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: ComponentEditorRootItem.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 9.5.2012
//
// Description:
// The root item in the component editor's navigation tree.
//-----------------------------------------------------------------------------

#include "ComponentEditorRootItem.h"

#include "ComponentEditorBusInterfacesItem.h"
#include "ComponentEditorTreeModel.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::ComponentEditorRootItem()
    //-----------------------------------------------------------------------------
    ComponentEditorRootItem::ComponentEditorRootItem(AL_KactusAPI::LibraryInterface* libHandler,
												 QSharedPointer<AL_IPXACTModels::Component> component,
												 ComponentEditorTreeModel* parent):
    ComponentEditorItem(libHandler, component, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::~ComponentEditorRootItem()
    //-----------------------------------------------------------------------------
    ComponentEditorRootItem::~ComponentEditorRootItem()
    {

    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::text()
    //-----------------------------------------------------------------------------
    QString ComponentEditorRootItem::text() const
    {
        return tr("root");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::isValid()
    //-----------------------------------------------------------------------------
    bool ComponentEditorRootItem::isValid() const
    {
        return true;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::editor()
    //-----------------------------------------------------------------------------
    ItemEditor* ComponentEditorRootItem::editor()
    {
        return nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::editor()
    //-----------------------------------------------------------------------------
    const ItemEditor* ComponentEditorRootItem::editor() const
    {
        return nullptr;
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::getTooltip()
    //-----------------------------------------------------------------------------
    QString ComponentEditorRootItem::getTooltip() const
    {
        return tr("The root item of the navigation tree");
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::addChildItem()
    //-----------------------------------------------------------------------------
    void ComponentEditorRootItem::addChildItem(QSharedPointer<ComponentEditorItem> childItem)
    {
        childItems_.append(childItem);
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::getBusInterfaceItem()
    //-----------------------------------------------------------------------------
    QSharedPointer<ComponentEditorItem> ComponentEditorRootItem::getBusInterfaceItem(QString const& interfaceName) const
    {
        // check all children
        for (const QSharedPointer<ComponentEditorItem> item : childItems_)
        {
            const QSharedPointer<ComponentEditorBusInterfacesItem> busIfsItem =
                item.dynamicCast<ComponentEditorBusInterfacesItem>();

            // if the child was for bus interfaces summary item
            if (busIfsItem)
            {
                return busIfsItem->getBusInterfaceItem(interfaceName);
            }
        }

        // if there was no item for bus interfaces summary
        return QSharedPointer<ComponentEditorItem>();
    }

    //-----------------------------------------------------------------------------
    // Function: ComponentEditorRootItem::onInterfaceAdded()
    //-----------------------------------------------------------------------------
    void ComponentEditorRootItem::onInterfaceAdded()
    {
        for (const QSharedPointer<ComponentEditorItem> item : childItems_)
        {
            const QSharedPointer<ComponentEditorBusInterfacesItem> busIfsItem =
                item.dynamicCast<ComponentEditorBusInterfacesItem>();

            // if the child was for bus interfaces summary item.
            if (busIfsItem)
            {            
                int childIndex = busIfsItem->children().count();
                model_->addItem(busIfsItem.data(), childIndex);
                busIfsItem->refreshEditor();
                return;
            }
        }
    }

}; // end of 'namespace AL_UI'
