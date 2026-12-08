//-----------------------------------------------------------------------------
// File: InterfaceGraphics.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 04.09.2015
//
// Description:
// <Short description of the class/file contents>
//-----------------------------------------------------------------------------

#pragma once






namespace AL_UI
{

    namespace InterfaceGraphics
{

    //-----------------------------------------------------------------------------
    // Function: getInterfaceDirection()
    //-----------------------------------------------------------------------------
    static AL_IPXACTModels::DirectionTypes::Direction getInterfaceDirection(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface_, 
        QSharedPointer<AL_IPXACTModels::Component> component) 
    {
        AL_IPXACTModels::DirectionTypes::Direction direction = AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID;

        if (busInterface_->getAbstractionTypes() && !busInterface_->getAbstractionTypes()->isEmpty())
        {
            if (busInterface_->getAbstractionTypes()->size() != 1)
            {
                direction = AL_IPXACTModels::DirectionTypes::INOUT;
            }

            else
            {
                QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction = busInterface_->getAbstractionTypes()->first();
                foreach (QString portName, abstraction->getPhysicalPortNames())
                {
                    QSharedPointer<AL_IPXACTModels::Port> port = component->getPort(portName);
                    if (port != 0)
                    {
                        if (direction == AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID)
                        {
                            direction = port->getDirection();
                        }
                        else if (direction != port->getDirection())
                        {
                            return AL_IPXACTModels::DirectionTypes::INOUT;
                        }
                    }
                }
            }
        }

        return direction;
    }

    static AL_IPXACTModels::TransactionalTypes::Initiative getInterfaceInitiative(QSharedPointer<AL_IPXACTModels::BusInterface> busInterface,
        QSharedPointer<AL_IPXACTModels::Component> component)
    {
        AL_IPXACTModels::TransactionalTypes::Initiative initiative = AL_IPXACTModels::TransactionalTypes::INITIATIVE_INVALID;

        if (busInterface->getAbstractionTypes() && !busInterface->getAbstractionTypes()->isEmpty())
        {
            if (busInterface->getAbstractionTypes()->size() != 1)
            {
                initiative = AL_IPXACTModels::TransactionalTypes::BOTH;
            }

            else
            {
                QSharedPointer<AL_IPXACTModels::AbstractionType> abstraction = busInterface->getAbstractionTypes()->first();
                foreach(QString portName, abstraction->getPhysicalPortNames())
                {
                    QSharedPointer<AL_IPXACTModels::Port> port = component->getPort(portName);
                    if (port != 0 && port->getTransactional() != 0)
                    {
                        AL_IPXACTModels::TransactionalTypes::Initiative portInitiative =
                            AL_IPXACTModels::TransactionalTypes::strToInitiative(port->getTransactional()->getInitiative());
                        if (initiative == AL_IPXACTModels::TransactionalTypes::INITIATIVE_INVALID)
                        {
                            initiative = portInitiative;
                        }
                        else if (initiative != portInitiative)
                        {
                            return AL_IPXACTModels::TransactionalTypes::BOTH;
                        }
                    }
                }
            }
        }

        return initiative;
    }
}

}; // end of 'namespace AL_UI'

