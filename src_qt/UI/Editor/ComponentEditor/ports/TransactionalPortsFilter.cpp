#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: TransactionalPortsFilter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 08.05.2019
//
// Description:
// Sorting proxy model for transactional ports.
//-----------------------------------------------------------------------------

#include "TransactionalPortsFilter.h"





#include <UI/Editor/ComponentEditor/ports/TransactionalPortColumns.h>

namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsFilter::TransactionalPortsFilter()
    //-----------------------------------------------------------------------------
    TransactionalPortsFilter::TransactionalPortsFilter(QSharedPointer<AL_KactusAPI::PortsInterface> portInterface, QObject* parent):
    PortsFilter(portInterface, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsFilter::nameColumn()
    //-----------------------------------------------------------------------------
    int TransactionalPortsFilter::nameColumn() const
    {
        return TransactionalPortColumns::NAME;
    }

    //-----------------------------------------------------------------------------
    // Function: TransactionalPortsFilter::portIsAccepted()
    //-----------------------------------------------------------------------------
    bool TransactionalPortsFilter::portIsAccepted(QString const& portName) const
    {
        if (getInterface()->portIsWire(portName.toStdString()))
        {
            return false;
        }
        else
        {
            return true;
        }
    }

}; // end of 'namespace AL_UI'