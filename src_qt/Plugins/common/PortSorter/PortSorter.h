//-----------------------------------------------------------------------------
// File: PortSorter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 05.08.2014
//
// Description:
// Interface for component port name sorter.
//-----------------------------------------------------------------------------

#pragma once

#include <KactusAPI/BuildOptionsH.h>



class Port;

namespace AL_Plugins
{

//-----------------------------------------------------------------------------
//! Interface for component port name sorter.
//-----------------------------------------------------------------------------
class PortSorter 
{
public:

	//! The destructor.
    virtual ~PortSorter() {};

    /*!
     *  Gets the sorted port names of a component.
     *
     *      @param [in] component   The component whose port names to find.
     *
     *      @return The sorted port names of a given component.
     */
    virtual QStringList sortedPortNames(QSharedPointer<AL_IPXACTModels::Component const> component) const = 0;

    /*!
     *  Gets the sorted ports of a component.
     *
     *      @param [in] component   The component whose ports to find.
     *
     *      @return The sorted ports of a given component.
     */
    virtual QList<QSharedPointer<AL_IPXACTModels::Port> > sortedPorts(QSharedPointer<AL_IPXACTModels::Component const> component) const = 0;
};

} // namespace AL_Plugins

