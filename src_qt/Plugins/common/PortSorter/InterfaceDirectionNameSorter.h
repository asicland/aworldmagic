//-----------------------------------------------------------------------------
// File: InterfaceDirectionNameSorter.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 05.08.2014
//
// Description:
// Class for sorting component port names by interface, direction and name.
//-----------------------------------------------------------------------------

#pragma once

#include "PortSorter.h"





namespace AL_Plugins
{

//-----------------------------------------------------------------------------
//! Class for sorting component port names by interface, direction and name.
//-----------------------------------------------------------------------------
class InterfaceDirectionNameSorter : public PortSorter
{
public:

	//! The constructor.
	InterfaceDirectionNameSorter();

	//! The destructor.
	~InterfaceDirectionNameSorter();

    /*!
     *  Gets the sorted port names of a component.
     *
     *      @param [in] component   The component whose port names to find.
     *
     *      @return The sorted port names of a given component.
     */
    virtual QStringList sortedPortNames(QSharedPointer<AL_IPXACTModels::Component const> component) const;

    /*!
     *  Gets the sorted ports of a component.
     *
     *      @param [in] component   The component whose ports to find.
     *
     *      @return The sorted ports of a given component.
     */
    virtual QList<QSharedPointer<AL_IPXACTModels::Port> > sortedPorts(QSharedPointer<AL_IPXACTModels::Component const> component) const;

private:

	// Disable copying.
	InterfaceDirectionNameSorter(InterfaceDirectionNameSorter const& rhs);
	InterfaceDirectionNameSorter& operator=(InterfaceDirectionNameSorter const& rhs);

    //! Helper struct for sorting port names.
    struct SortKey 
    {
        QString interfaceName;              //<! The name of the port's interface.
        AL_IPXACTModels::DirectionTypes::Direction portDirection;   //<! The direction of the port.
        QSharedPointer<AL_IPXACTModels::Port> port;                   //<! The name of the port.

        //! Convenience constructor for SortKey.
        SortKey(QString interfaceName, AL_IPXACTModels::DirectionTypes::Direction direction, QSharedPointer<AL_IPXACTModels::Port> port) : 
            interfaceName(interfaceName), portDirection(direction), port(port)  {}

        //! Comparison operator for sorting.
        bool operator<(SortKey const& other) const;
    };
};

} // namespace AL_Plugins

