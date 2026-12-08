#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: InterfaceDirectionNameSorter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 05.08.2014
//
// Description:
// Class for sorting component port names by interface, direction and name.
//-----------------------------------------------------------------------------

#include "InterfaceDirectionNameSorter.h"



namespace AL_Plugins
{

//-----------------------------------------------------------------------------
// Function: InterfaceDirectionNameSorter::InterfaceDirectionNameSorter()
//-----------------------------------------------------------------------------
InterfaceDirectionNameSorter::InterfaceDirectionNameSorter()
{

}

//-----------------------------------------------------------------------------
// Function: InterfaceDirectionNameSorter::InterfaceDirectionNameSorter()
//-----------------------------------------------------------------------------
InterfaceDirectionNameSorter::~InterfaceDirectionNameSorter()
{

}

//-----------------------------------------------------------------------------
// Function: InterfaceDirectionNameSorter::sortedPortsNames()
//-----------------------------------------------------------------------------
QStringList InterfaceDirectionNameSorter::sortedPortNames(QSharedPointer<AL_IPXACTModels::Component const> component) const
{
    QStringList portNames;

    QList<QSharedPointer<AL_IPXACTModels::Port> > ports = sortedPorts(component);

    foreach(QSharedPointer<AL_IPXACTModels::Port> port, ports)
    {
        portNames.append(port->name());
    }

    return portNames;
}

//-----------------------------------------------------------------------------
// Function: InterfaceDirectionNameSorter::sortedPorts()
//-----------------------------------------------------------------------------
QList<QSharedPointer<AL_IPXACTModels::Port> > InterfaceDirectionNameSorter::sortedPorts(QSharedPointer<AL_IPXACTModels::Component const> component) const
{
    if (component.isNull())
    {
        return QList<QSharedPointer<AL_IPXACTModels::Port> >();
    }

    QMap<SortKey, QSharedPointer<AL_IPXACTModels::Port> > sortedPorts;
    foreach(QSharedPointer<AL_IPXACTModels::Port> port, *component->getPorts())
    {
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface> > > busInterfaces =
            component->getInterfacesUsedByPort(port->name());

        if (busInterfaces->size() == 1)
        {
            SortKey key(busInterfaces->first()->name(), port->getDirection(), port);
            sortedPorts.insert(key, port);
        }
        else if (!busInterfaces->isEmpty())
        {
            SortKey key("several", port->getDirection(), port);
            sortedPorts.insert(key, port);
        }
        else
        {
            SortKey key("none", port->getDirection(), port);
            sortedPorts.insert(key, port);
        }
    }

    return sortedPorts.values();
}

//-----------------------------------------------------------------------------
// Function: InterfaceDirectionNameSorter::Sorter::operator<()
//-----------------------------------------------------------------------------
bool InterfaceDirectionNameSorter::SortKey::operator<(SortKey const& other) const
{
    if (interfaceName != other.interfaceName)
    {
        if (interfaceName == "none")
        {
            return false;
        }
        else if (other.interfaceName == "none")
        {
            return true;
        }    
        else if (interfaceName == "several")
        {
            return false;
        }
        else if (other.interfaceName == "several")
        {
            return true;
        }
        else
        {
            return interfaceName < other.interfaceName;
        }
    }

    if (portDirection != other.portDirection)
    {
        return portDirection < other.portDirection;
    }

    int less = port->name().compare(other.port->name(), Qt::CaseInsensitive);

    if (less == 0)
    {
        return port->name().compare(other.port->name(), Qt::CaseSensitive) < 0;
    }
    
    return less < 0;
}

} // namespace AL_Plugins
