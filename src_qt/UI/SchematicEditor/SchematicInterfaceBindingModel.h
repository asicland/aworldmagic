#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>



namespace AL_UI
{
    class SchematicInterfaceBindingModel
    {
    public:
        SchematicInterfaceBindingModel();

        bool registerInterfaceDescriptor(const SchematicInterfaceDescriptor& descriptor);
        QList<SchematicInterfaceDescriptor> descriptorsForComponent(const QString& componentInstanceId) const;
        SchematicInterfaceDescriptor findByInterfacePath(const QString& componentInstanceId, const QString& interfacePath) const;
        bool hasInterfacePath(const QString& componentInstanceId, const QString& interfacePath) const;
        bool validateUniqueness(const QString& componentInstanceId) const;
        void clearComponent(const QString& componentInstanceId);
        void clearAll();

    private:
        QString identityKey(const QString& componentInstanceId, const QString& interfacePath) const;

    private:
        QHash<QString, SchematicInterfaceDescriptor> descriptorsByIdentity_;
        QHash<QString, QList<QString> > identitiesByComponent_;
    };
}



