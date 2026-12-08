#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: BusInterfaceListFiller.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 13.02.2019
//
// Description:
// Fills a list with bus interfaces.
//-----------------------------------------------------------------------------

#include "BusInterfaceListFiller.h"




namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: BusInterfaceListFiller::initializeList()
    //-----------------------------------------------------------------------------
    void BusInterfaceListFiller::initializeList(QStandardItemModel* selectedList,
        QSharedPointer<AL_IPXACTModels::Component> containingComponent) const
    {
        for (auto busInterface : *containingComponent->getBusInterfaces())
        {
            General::InterfaceMode busMode = busInterface->getInterfaceMode();
            if (busMode != General::MONITOR)
            {
                QIcon modeIcon(AL_KactusAPI::BusInterfaceUtilities::getIconPath(busMode));
                QStandardItem* newBusItem = new QStandardItem(modeIcon, busInterface->name());
                newBusItem->setEditable(false);
                selectedList->appendRow(newBusItem);
            }
        }
    }

}; // end of 'namespace AL_UI'