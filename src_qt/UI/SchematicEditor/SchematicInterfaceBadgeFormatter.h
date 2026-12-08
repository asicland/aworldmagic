#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicInterfaceDescriptor;

    class SchematicInterfaceBadgeFormatter
    {
    public:
        SchematicInterfaceBadgeFormatter();

        QString formatBusShortName(const VLNV& busDefVLNV) const;
        QString formatVLNVCompact(const VLNV& vlnv) const;
        QStringList formatTooltipLines(const SchematicInterfaceDescriptor& descriptor) const;
    };
}



