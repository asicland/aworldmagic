#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicConnectionMeaningSnapshot.h>
#include <UI/SchematicEditor/SchematicInterfaceBadgeFormatter.h>
#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>



namespace AL_UI
{
    class SchematicInterfaceVisualAnnotationResolver
    {
    public:
        SchematicInterfaceVisualAnnotationResolver();

        QString resolveConnectorLabelText(const SchematicInterfaceDescriptor& descriptor) const;
        QString resolveBusBadgeText(const SchematicInterfaceDescriptor& descriptor) const;
        QString resolveConnectorTooltip(const SchematicInterfaceDescriptor& descriptor) const;
        QString resolveConnectionMeaningLabel(const SchematicConnectionMeaningSnapshot& snapshot) const;

    private:
        SchematicInterfaceBadgeFormatter badgeFormatter_;
    };
}



