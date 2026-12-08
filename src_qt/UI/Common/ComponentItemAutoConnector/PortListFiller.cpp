#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: PortListFiller.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 12.02.2019
//
// Description:
// Fills a list with ports.
//-----------------------------------------------------------------------------

#include "PortListFiller.h"

#include <UI/Common/PortUtilities.h>


namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: PortListFiller::initializeList()
    //-----------------------------------------------------------------------------
    void PortListFiller::initializeList(QStandardItemModel* selectedList,
        QSharedPointer<AL_IPXACTModels::Component> containingComponent) const
    {
        for (auto port : *containingComponent->getPorts())
        {
            QString iconPath = PortUtilities::getDirectionIconPath(port->getDirection());

            QStandardItem* portItem = new QStandardItem(QIcon(iconPath), port->name());
            portItem->setEditable(false);

            selectedList->appendRow(portItem);
        }
    }

}; // end of 'namespace AL_UI'