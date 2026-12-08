#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectorInterfaceMap.h>
#include <UI/SchematicEditor/SchematicInterfaceBindingModel.h>
#include <UI/SchematicEditor/SchematicComponentVLNVRegistry.h>



namespace AL_UI
{
    class SchematicInterfaceMetadataResolver
    {
    public:
        SchematicInterfaceMetadataResolver();

        VLNV resolveComponentVLNVFromDropPayload(const VLNV& payloadVLNV) const;

        bool resolveInterfaceDescriptorsFromComponent(const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors,
            SchematicComponentVLNVRegistry* registry,
            SchematicInterfaceBindingModel* bindingModel) const;

        bool resolveConnectorBinding(const QString& componentInstanceId,
            const QString& connectorId,
            const QString& interfacePath,
            SchematicInterfaceBindingModel* bindingModel,
            SchematicConnectorInterfaceMap* connectorMap) const;

        bool rebuildBindingsForLoadedComponent(
            const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors,
            SchematicComponentVLNVRegistry* registry,
            SchematicInterfaceBindingModel* bindingModel,
            SchematicConnectorInterfaceMap* connectorMap) const;

        bool rebuildBindingsForReplacementComponent(
            const QString& componentInstanceId,
            const VLNV& componentVLNV,
            const QList<SchematicInterfaceDescriptor>& descriptors,
            SchematicComponentVLNVRegistry* registry,
            SchematicInterfaceBindingModel* bindingModel,
            SchematicConnectorInterfaceMap* connectorMap) const;
    };
}



