#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicInterfaceDescriptor;

    struct SchematicConnectorInterfaceBinding
    {
        QString componentInstanceId;
        QString connectorId;
        QString interfacePath;
        QString interfaceName;
        VLNV componentVLNV;
        VLNV busDefVLNV;
        VLNV absDefVLNV;
        bool broken;

        SchematicConnectorInterfaceBinding();

        QString canonicalIdentity() const;
        bool isComplete() const;
    };

    class SchematicConnectorInterfaceMap
    {
    public:
        SchematicConnectorInterfaceMap();

        bool bindConnectorToInterface(const QString& componentInstanceId, const QString& connectorId, const SchematicInterfaceDescriptor& descriptor);
        bool hasBindingForConnector(const QString& componentInstanceId, const QString& connectorId) const;
        SchematicConnectorInterfaceBinding bindingForConnector(const QString& componentInstanceId, const QString& connectorId) const;
        bool requireSingleBinding(const QString& componentInstanceId, const QString& connectorId) const;
        void clearConnectorBinding(const QString& componentInstanceId, const QString& connectorId);
        void clearAll();

        void clearComponentBindings(const QString& componentInstanceId);

    private:
        QString connectorKey(const QString& componentInstanceId, const QString& connectorId) const;

    private:
        QHash<QString, SchematicConnectorInterfaceBinding> bindingsByConnector_;
    };
}



