#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterfaceBadgeFormatter.h>

#include <UI/SchematicEditor/SchematicInterfaceDescriptor.h>



namespace AL_UI
{
    SchematicInterfaceBadgeFormatter::SchematicInterfaceBadgeFormatter()
    {

    }

    QString SchematicInterfaceBadgeFormatter::formatBusShortName(const VLNV& busDefVLNV) const
    {
        return busDefVLNV.isValid() ? busDefVLNV.getName() : QString();
    }

    QString SchematicInterfaceBadgeFormatter::formatVLNVCompact(const VLNV& vlnv) const
    {
        return vlnv.isValid() ? vlnv.toString() : QString();
    }

    QStringList SchematicInterfaceBadgeFormatter::formatTooltipLines(const SchematicInterfaceDescriptor& descriptor) const
    {
        QStringList lines;
        lines << QStringLiteral("Interface: %1").arg(descriptor.interfaceName)
            << QStringLiteral("Path: %1").arg(descriptor.interfacePath)
            << QStringLiteral("Component: %1").arg(descriptor.componentInstanceId)
            << QStringLiteral("Component VLNV: %1").arg(formatVLNVCompact(descriptor.componentVLNV))
            << QStringLiteral("BusDef VLNV: %1").arg(formatVLNVCompact(descriptor.busDefVLNV))
            << QStringLiteral("AbsDef VLNV: %1").arg(formatVLNVCompact(descriptor.absDefVLNV));

        if (descriptor.isBroken())
        {
            lines << QStringLiteral("Status: BROKEN");

            if (!descriptor.brokenReason().isEmpty())
            {
                lines << QStringLiteral("Reason: %1").arg(descriptor.brokenReason());
            }
        }

        return lines;
    }
}
