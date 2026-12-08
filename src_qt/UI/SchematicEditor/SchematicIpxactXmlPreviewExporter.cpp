#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicIpxactXmlPreviewExporter.h>

#include <IPXACTModels/Design/ActiveInterface.h>
#include <IPXACTModels/Design/DesignWriter.h>
#include <IPXACTModels/Design/Interconnection.h>



namespace AL_UI
{
    SchematicIpxactXmlPreviewResult SchematicIpxactXmlPreviewExporter::exportPreview(const SchematicIpxactDesignBuildResult& designBuildResult) const
    {
        //qInfo() << "[PHASE6H3_XML_EXPORT_PREVIEW_BEGIN]"
        //    << "componentInstanceCount=" << designBuildResult.componentInstanceCount
        //    << "interconnectionCount=" << designBuildResult.interconnectionCount
        //    << "awmSchematicComponentLayoutCount="
        //    << designBuildResult.awmSchematicComponentLayoutCount
        //    << "awmSchematicRouteHintCount=" << designBuildResult.awmSchematicRouteHintCount;

        SchematicIpxactXmlPreviewResult result;
        result.previewFilePath = QStringLiteral("N/A");

        if (designBuildResult.design.isNull())
        {
            result.warnings.append(QStringLiteral("design-object-missing"));

            qWarning() << "[PHASE6H3_XML_EXPORT_PREVIEW_SKIPPED]"
                << "reason=design-object-missing";

            return result;
        }

        QString designXml;

        QXmlStreamWriter writer(&designXml);
        writer.setAutoFormatting(true);

        AL_IPXACTModels::DesignWriter designWriter;
        designWriter.writeDesign(writer, designBuildResult.design);

        result.designWriterCall = true;

        const QString awmPreviewXml = buildAwmSchematicPreviewXml(designBuildResult);

        result.xmlPreview = injectAwmSchematicPreview(designXml, awmPreviewXml);
        result.xmlLength = result.xmlPreview.length();
        result.xmlPreviewGenerated = result.xmlLength > 0;
        result.success = result.xmlPreviewGenerated;

        result.componentInstanceCount = countXmlMarker(result.xmlPreview, QStringLiteral("<ipxact:componentInstance>"));
        result.interconnectionCount = countXmlMarker(result.xmlPreview, QStringLiteral("<ipxact:interconnection>"));
        result.activeInterfaceCount = countXmlMarker(result.xmlPreview, QStringLiteral("<ipxact:activeInterface"));
        result.awmSchematicElementCount = countXmlMarker(result.xmlPreview, QStringLiteral("<awm:schematic"));

        if (result.componentInstanceCount < designBuildResult.componentInstanceCount)
        {
            result.warnings.append(QStringLiteral("component-instance-xml-count-below-build-count"));
        }

        if (result.interconnectionCount < designBuildResult.interconnectionCount)
        {
            result.warnings.append(QStringLiteral("interconnection-xml-count-below-build-count"));
        }

        if (result.activeInterfaceCount < designBuildResult.interconnectionCount * 2)
        {
            result.warnings.append(QStringLiteral("active-interface-xml-count-below-expected"));
        }

        if (!designBuildResult.design->getInterconnections().isNull())
        {
            for (const QSharedPointer<AL_IPXACTModels::Interconnection>& interconnection : *designBuildResult.design->getInterconnections())
            {
                if (interconnection.isNull() || interconnection->getStartInterface().isNull())
                {
                    continue;
                }

                const QSharedPointer<AL_IPXACTModels::ActiveInterface> source = interconnection->getStartInterface();

                QSharedPointer<AL_IPXACTModels::ActiveInterface> target;

                if (!interconnection->getActiveInterfaces().isNull() &&
                    !interconnection->getActiveInterfaces()->isEmpty())
                {
                    target = interconnection->getActiveInterfaces()->first();
                }

                //qInfo() << "[PHASE6H3_INTERCONNECTION_XML_PROOF]"
                //    << "connectionId=" << interconnection->name()
                //    << "sourceComponentRef=" << source->getComponentReference()
                //    << "sourceBusRef=" << source->getBusReference()
                //    << "targetComponentRef="
                //    << (!target.isNull() ? target->getComponentReference() : QString())
                //    << "targetBusRef=" << (!target.isNull() ? target->getBusReference() : QString())
                //    << "activeInterfaceXmlCount=" << (!target.isNull() ? 2 : 1);
            }
        }

        //qInfo() << "[PHASE6H3_XML_EXPORT_PREVIEW_GENERATED]"
        //    << "xmlPreviewGenerated=" << result.xmlPreviewGenerated
        //    << "xmlLength=" << result.xmlLength
        //    << "componentInstanceXmlCount=" << result.componentInstanceCount
        //    << "interconnectionXmlCount=" << result.interconnectionCount
        //    << "activeInterfaceXmlCount=" << result.activeInterfaceCount
        //    << "awmSchematicElementCount=" << result.awmSchematicElementCount
        //    << "previewFileWritten=" << result.previewFileWritten
        //    << "officialSave=" << result.officialSave
        //    << "reloadTriggered=" << result.reloadTriggered
        //    << "undoMutation=" << result.undoMutation
        //    << "ipxactComponentMutation=" << result.ipxactComponentMutation
        //    << "libraryMutation=" << result.libraryMutation
        //    << "sceneDirectXmlWriter=" << result.sceneDirectXmlWriter
        //    << "sceneDirectDesignWriter=" << result.sceneDirectDesignWriter;

        //qInfo() << "[PHASE6H3_FORBIDDEN_PATH_GUARD]"
        //    << "officialSave=" << result.officialSave
        //    << "reloadTriggered=" << result.reloadTriggered
        //    << "undoMutation=" << result.undoMutation
        //    << "ipxactComponentMutation=" << result.ipxactComponentMutation
        //    << "libraryMutation=" << result.libraryMutation
        //    << "sceneDirectXmlWriter=" << result.sceneDirectXmlWriter
        //    << "sceneDirectDesignWriter=" << result.sceneDirectDesignWriter;

        return result;
    }

    QString SchematicIpxactXmlPreviewExporter::buildAwmSchematicPreviewXml(const SchematicIpxactDesignBuildResult& designBuildResult) const
    {
        QString awmXml;

        QXmlStreamWriter writer(&awmXml);

        writer.setAutoFormatting(true);

        writer.writeStartElement(QStringLiteral("ipxact:vendorExtensions"));
        writer.writeStartElement(QStringLiteral("awm:schematic"));
        writer.writeAttribute(QStringLiteral("xmlns:awm"), QStringLiteral("https://aworldmagic/preview/schematic"));
        writer.writeAttribute(QStringLiteral("schemaVersion"), designBuildResult.awmSchematicSchemaVersion);

        writer.writeStartElement(QStringLiteral("awm:componentLayouts"));

        for (const SchematicIpxactAwLayoutCandidate& layout : designBuildResult.awmComponentLayouts)
        {
            writer.writeStartElement(QStringLiteral("awm:componentLayout"));
            writer.writeAttribute(QStringLiteral("componentInstanceId"), layout.componentInstanceId);
            writer.writeAttribute(QStringLiteral("displayName"), layout.displayName);
            writer.writeAttribute(QStringLiteral("x"), QString::number(layout.blockRect.x()));
            writer.writeAttribute(QStringLiteral("y"), QString::number(layout.blockRect.y()));
            writer.writeAttribute(QStringLiteral("width"), QString::number(layout.blockRect.width()));
            writer.writeAttribute(QStringLiteral("height"), QString::number(layout.blockRect.height()));
            writer.writeEndElement();
        }

        writer.writeEndElement();

        writer.writeStartElement(QStringLiteral("awm:connectionRouteHints"));

        for (const SchematicIpxactAwRouteHintCandidate& routeHint : designBuildResult.awmRouteHints)
        {
            writer.writeStartElement(QStringLiteral("awm:connectionRouteHint"));
            writer.writeAttribute(QStringLiteral("connectionId"), routeHint.connectionId);
            writer.writeAttribute(QStringLiteral("routeKind"), routeHint.routeKind);
            writer.writeAttribute(QStringLiteral("routeLane"), routeHint.routeLane);
            writer.writeAttribute(QStringLiteral("laneOffset"), QString::number(routeHint.laneOffset));
            writer.writeAttribute(QStringLiteral("sourceAnchorX"), QString::number(routeHint.sourceAnchor.x()));
            writer.writeAttribute(QStringLiteral("sourceAnchorY"), QString::number(routeHint.sourceAnchor.y()));
            writer.writeAttribute(QStringLiteral("targetAnchorX"), QString::number(routeHint.targetAnchor.x()));
            writer.writeAttribute(QStringLiteral("targetAnchorY"), QString::number(routeHint.targetAnchor.y()));

            writer.writeStartElement(QStringLiteral("awm:previewPath"));

            for (const QPointF& point : routeHint.previewPathPoints)
            {
                writer.writeStartElement(QStringLiteral("awm:point"));
                writer.writeAttribute(QStringLiteral("x"), QString::number(point.x()));
                writer.writeAttribute(QStringLiteral("y"), QString::number(point.y()));
                writer.writeEndElement();
            }

            writer.writeEndElement();
            writer.writeEndElement();
        }

        writer.writeEndElement();
        writer.writeEndElement();
        writer.writeEndElement();

        return awmXml;
    }

    QString SchematicIpxactXmlPreviewExporter::injectAwmSchematicPreview(const QString& designXml, const QString& awmXml) const
    {
        if (awmXml.trimmed().isEmpty())
        {
            return designXml;
        }

        const QString closingDesign = QStringLiteral("</ipxact:design>");

        const int closingIndex = designXml.lastIndexOf(closingDesign);

        if (closingIndex < 0)
        {
            return designXml + QStringLiteral("\n") + awmXml;
        }

        QString xml = designXml;
        xml.insert(closingIndex, awmXml + QStringLiteral("\n"));

        return xml;
    }

    int SchematicIpxactXmlPreviewExporter::countXmlMarker(const QString& xml, const QString& marker) const
    {
        int count = 0;
        int index = xml.indexOf(marker);

        while (index >= 0)
        {
            ++count;

            index = xml.indexOf(marker, index + marker.length());
        }

        return count;
    }
}
