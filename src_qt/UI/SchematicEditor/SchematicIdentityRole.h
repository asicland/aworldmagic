#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    namespace SchematicIdentityRole
    {
        enum Role
        {
            KindRole = Qt::UserRole + 4100,
            ComponentInstanceIdRole = Qt::UserRole + 4101,
            TopIoIdentityRole = Qt::UserRole + 4102,
            ConnectorIdRole = Qt::UserRole + 4103,
            InterfacePathRole = Qt::UserRole + 4104,
            ConnectionIdRole = Qt::UserRole + 4105,
            HiddenEndpointIdRole = Qt::UserRole + 4106
        };

        enum Kind
        {
            InvalidKind = 0,
            ComponentBlock,
            TopIoBlock,
            Port
        };
    }
}



