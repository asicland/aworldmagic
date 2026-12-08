#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectorInterfaceMap.h>



namespace AL_UI
{
    class SchematicConnectionMeaningSnapshot
    {
    public:
        SchematicConnectionMeaningSnapshot();

        static SchematicConnectionMeaningSnapshot fromCreatedConnectionBindings(
            const SchematicConnectorInterfaceBinding& startBinding,
            const SchematicConnectorInterfaceBinding& endBinding);

        static SchematicConnectionMeaningSnapshot fromCreatedConnectionBindingsWithInstrumentation(
            const SchematicConnectorInterfaceBinding& startBinding,
            const SchematicConnectorInterfaceBinding& endBinding,
            bool isAfterValidationPass,
            bool isPreview);

        bool isMeaningResolved() const;

    public:
        SchematicConnectorInterfaceBinding startBinding;
        SchematicConnectorInterfaceBinding endBinding;

        VLNV resolvedBusDefVLNV;
        VLNV resolvedAbsDefVLNV;

        bool meaningResolved;
    };
}



