#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicInterfaceVisualAnnotationResolver.h>



namespace AL_UI
{
    Q_LOGGING_CATEGORY(lcPhase3AnnotationResolver, "phase3.annotationresolver")

    SchematicInterfaceVisualAnnotationResolver::SchematicInterfaceVisualAnnotationResolver()
        : badgeFormatter_()
    {

    }

    QString SchematicInterfaceVisualAnnotationResolver::resolveConnectorLabelText(const SchematicInterfaceDescriptor& descriptor) const
    {
        const QString label = descriptor.interfaceName;

        //qInfo(lcPhase3AnnotationResolver) << "[PHASE3][INTERFACE_DESCRIPTOR]"
        //    << "instance=" << descriptor.componentInstanceId
        //    << "interface=" << descriptor.interfacePath
        //    << "label=" << label;

        return label;
    }

    QString SchematicInterfaceVisualAnnotationResolver::resolveBusBadgeText(const SchematicInterfaceDescriptor& descriptor) const
    {
        return badgeFormatter_.formatBusShortName(descriptor.busDefVLNV);
    }

    QString SchematicInterfaceVisualAnnotationResolver::resolveConnectorTooltip(const SchematicInterfaceDescriptor& descriptor) const
    {
        const QStringList lines = badgeFormatter_.formatTooltipLines(descriptor);

        return lines.join(QStringLiteral("\n"));
    }

    QString SchematicInterfaceVisualAnnotationResolver::resolveConnectionMeaningLabel(const SchematicConnectionMeaningSnapshot& snapshot) const
    {
        if (!snapshot.isMeaningResolved())
        {
            return QString();
        }

        const QString meaningLabel =
            QStringLiteral("%1 / %2")
            .arg(snapshot.resolvedBusDefVLNV.getName())
            .arg(snapshot.resolvedAbsDefVLNV.getName());

        //qInfo(lcPhase3AnnotationResolver) << "[PHASE3][SNAPSHOT]"
        //    << "meaningLabel=" << meaningLabel;

        return meaningLabel;
    }
}