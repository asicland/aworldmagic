#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicAwmReloadRoundTripVerifier.h>



namespace AL_UI
{
    namespace
    {
        const double kRuntimeLayoutMeaningTolerance = 0.001;

        struct ReloadedLayoutPoint
        {
            double x = 0.0;
            double y = 0.0;
        };

        bool isVendorExtensionsElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("ipxact:vendorExtensions") ||
                element.localName() == QStringLiteral("vendorExtensions");
        }

        bool isAwmSchematicElement(const QDomElement& element)
        {
            return element.tagName() == QStringLiteral("awm:schematic") ||
                (element.localName() == QStringLiteral("schematic") &&
                    element.prefix() == QStringLiteral("awm"));
        }

        bool isElementNamed(const QDomElement& element, const QString& localName)
        {
            return element.localName() == localName ||
                element.tagName() == QStringLiteral("awm:%1").arg(localName);
        }

        bool readCoordinate(const QDomElement& element, const QString& attributeName)
        {
            if (!element.hasAttribute(attributeName))
            {
                return false;
            }

            bool ok = false;

            element.attribute(attributeName).trimmed().toDouble(&ok);

            return ok;
        }

        bool readCoordinateValue(const QDomElement& element, const QString& attributeName, double* value)
        {
            if (value == nullptr || !element.hasAttribute(attributeName))
            {
                return false;
            }

            bool ok = false;

            const double parsed = element.attribute(attributeName).trimmed().toDouble(&ok);

            if (!ok)
            {
                return false;
            }

            *value = parsed;

            return true;
        }

        bool coordinatesMatch(double expectedX, double expectedY, const QPointF& actual)
        {
            return qAbs(expectedX - actual.x()) <= kRuntimeLayoutMeaningTolerance &&
                qAbs(expectedY - actual.y()) <= kRuntimeLayoutMeaningTolerance;
        }

        QString topIoIdentityKey(const QString& ownerDesignId, const QString& busInterfaceName)
        {
            return ownerDesignId.trimmed() + QLatin1Char('|') + busInterfaceName.trimmed();
        }

        bool textMentionsRoute(const QDomElement& element)
        {
            QString text = element.tagName() + QLatin1Char(' ') + element.localName();

            const QDomNamedNodeMap attributes = element.attributes();

            for (int index = 0; index < attributes.count(); ++index)
            {
                const QDomNode node = attributes.item(index);

                text += QLatin1Char(' ') + node.nodeName() + QLatin1Char('=') + node.nodeValue();
            }

            return text.toLower().contains(QStringLiteral("route"));
        }

        bool textMentionsDelete(const QDomElement& element)
        {
            QString text = element.tagName() + QLatin1Char(' ') + element.localName();

            const QDomNamedNodeMap attributes = element.attributes();

            for (int index = 0; index < attributes.count(); ++index)
            {
                const QDomNode node = attributes.item(index);

                text += QLatin1Char(' ') + node.nodeName() + QLatin1Char('=') + node.nodeValue();
            }

            const QString lower = text.toLower();

            return lower.contains(QStringLiteral("delete")) ||
                lower.contains(QStringLiteral("deleted")) ||
                lower.contains(QStringLiteral("deletion"));
        }

        QDomElement firstRootVendorExtensionsElement(const QDomElement& root)
        {
            QDomNode child = root.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement element = child.toElement();

                    if (isVendorExtensionsElement(element))
                    {
                        return element;
                    }
                }

                child = child.nextSibling();
            }

            return QDomElement();
        }

        void collectAwmSchematicDescendants(const QDomElement& element, QList<QDomElement>* descendants)
        {
            if (descendants == nullptr)
            {
                return;
            }

            QDomNode child = element.firstChild();

            while (!child.isNull())
            {
                if (child.isElement())
                {
                    const QDomElement childElement = child.toElement();

                    descendants->append(childElement);

                    collectAwmSchematicDescendants(childElement, descendants);
                }

                child = child.nextSibling();
            }
        }
    }

    AwmSchematicReloadVerificationResult SchematicAwmReloadRoundTripVerifier::verifyFile(
        const QString& reloadTargetPath,
        int expectedComponentLayoutCount,
        int expectedTopIoLayoutCount,
        const SchematicAwmWritebackCandidate& runtimeLayoutSnapshot)
    {
        AwmSchematicReloadVerificationResult result;
        result.componentLayoutExpectedCount = expectedComponentLayoutCount;
        result.topIoLayoutExpectedCount = expectedTopIoLayoutCount;

        const QFileInfo targetInfo(reloadTargetPath);

        result.targetExists = targetInfo.exists() && targetInfo.isFile();

        if (!result.targetExists)
        {
            result.failedStage = QStringLiteral("target_validation");
            result.failureReason = QStringLiteral("reload_target_missing");

            return result;
        }

        QFile targetFile(reloadTargetPath);

        result.targetReadable = targetFile.open(QIODevice::ReadOnly | QIODevice::Text);

        if (!result.targetReadable)
        {
            result.failedStage = QStringLiteral("target_validation");
            result.failureReason = QStringLiteral("reload_target_unreadable");

            return result;
        }

        const QByteArray xmlBytes = targetFile.readAll();

        targetFile.close();

        QString parseError;

        int parseLine = 0;
        int parseColumn = 0;

        QDomDocument document;
        //result.xmlParseOk = document.setContent(xmlBytes, true, &parseError, &parseLine, &parseColumn); // NOTE : Deprecated after QT6.5

        QDomDocument::ParseResult docResult = document.setContent(xmlBytes, QDomDocument::ParseOption::Default);

        result.xmlParseOk = docResult.operator bool();

        if (docResult)
        {
            result.failedStage = QStringLiteral("xml_parse");
            result.failureReason = QStringLiteral("xml_parse_failed");

            return result;
        }

        const QDomElement root = document.documentElement();
        const QDomElement vendorExtensions = firstRootVendorExtensionsElement(root);

        result.rootDesignVendorExtensionsFound = !vendorExtensions.isNull();

        if (!result.rootDesignVendorExtensionsFound)
        {
            result.failedStage = QStringLiteral("awm_schematic_parse");
            result.failureReason = QStringLiteral("root_design_vendor_extensions_missing");

            return result;
        }

        QList<QDomElement> schematics;

        QDomNode vendorChild = vendorExtensions.firstChild();

        while (!vendorChild.isNull())
        {
            if (vendorChild.isElement())
            {
                const QDomElement element = vendorChild.toElement();

                if (isAwmSchematicElement(element))
                {
                    schematics.append(element);
                }
            }

            vendorChild = vendorChild.nextSibling();
        }

        result.awmSchematicCount = schematics.size();

        if (result.awmSchematicCount != 1)
        {
            result.failedStage = QStringLiteral("awm_schematic_parse");
            result.failureReason = QStringLiteral("awm_schematic_count_invalid");

            return result;
        }

        const QDomElement schematic = schematics.first();

        result.schemaVersionValue = schematic.attribute(QStringLiteral("schemaVersion")).trimmed();
        result.schemaVersionFound = schematic.hasAttribute(QStringLiteral("schemaVersion"));
        result.schemaVersionReadable = !result.schemaVersionValue.isEmpty();

        if (!result.schemaVersionFound || !result.schemaVersionReadable)
        {
            result.failedStage = QStringLiteral("awm_schematic_parse");
            result.failureReason = QStringLiteral("schema_version_missing");

            return result;
        }

        QSet<QString> componentIds;
        QSet<QString> topIoIds;
        QHash<QString, ReloadedLayoutPoint> reloadedComponents;
        QHash<QString, ReloadedLayoutPoint> reloadedTopIos;

        bool componentIdentityValid = true;
        bool componentCoordinatesValid = true;
        bool topIoIdentityValid = true;
        bool topIoCoordinatesValid = true;

        QList<QDomElement> schematicDescendants;

        collectAwmSchematicDescendants(schematic, &schematicDescendants);

        for (const QDomElement& element : schematicDescendants)
        {
            if (isElementNamed(element, QStringLiteral("componentLayout")))
            {
                ++result.componentLayoutReloadedCount;

                const QString componentInstanceId = element.attribute(QStringLiteral("componentInstanceId")).trimmed();
                
                if (componentInstanceId.isEmpty() || componentIds.contains(componentInstanceId))
                {
                    componentIdentityValid = false;
                }

                componentIds.insert(componentInstanceId);

                componentCoordinatesValid =
                    componentCoordinatesValid &&
                    readCoordinate(element, QStringLiteral("x")) &&
                    readCoordinate(element, QStringLiteral("y"));

                ReloadedLayoutPoint point;

                if (readCoordinateValue(element, QStringLiteral("x"), &point.x) &&
                    readCoordinateValue(element, QStringLiteral("y"), &point.y))
                {
                    reloadedComponents.insert(componentInstanceId, point);
                }
            }
            else if (isElementNamed(element, QStringLiteral("topIoLayout")))
            {
                ++result.topIoLayoutReloadedCount;

                const QString busInterfaceName = element.attribute(QStringLiteral("busInterfaceName")).trimmed();
                const QString ownerDesignId = element.attribute(QStringLiteral("ownerDesignId")).trimmed();
                const QString topIoId = topIoIdentityKey(ownerDesignId, busInterfaceName);

                if (busInterfaceName.isEmpty() || topIoIds.contains(topIoId))
                {
                    topIoIdentityValid = false;
                }

                topIoIds.insert(topIoId);

                topIoCoordinatesValid =
                    topIoCoordinatesValid &&
                    readCoordinate(element, QStringLiteral("x")) &&
                    readCoordinate(element, QStringLiteral("y"));

                ReloadedLayoutPoint point;

                if (readCoordinateValue(element, QStringLiteral("x"), &point.x) &&
                    readCoordinateValue(element, QStringLiteral("y"), &point.y))
                {
                    reloadedTopIos.insert(topIoId, point);
                }
            }

            result.routePersistence = result.routePersistence || textMentionsRoute(element);
            result.deletePersistenceOpened = result.deletePersistenceOpened || textMentionsDelete(element);
        }

        result.routePointPersistence = result.routePersistence;
        result.componentDeletionWriteback = result.deletePersistenceOpened;
        result.interconnectionDeletionWriteback = result.deletePersistenceOpened;

        result.componentLayoutCountMatches = result.componentLayoutReloadedCount == result.componentLayoutExpectedCount;
        result.topIoLayoutCountMatches = result.topIoLayoutReloadedCount == result.topIoLayoutExpectedCount;
        result.componentIdentityMatches = componentIdentityValid && result.componentLayoutCountMatches;
        result.componentCoordinateMatches = componentCoordinatesValid && result.componentLayoutCountMatches;
        result.topIoIdentityMatches = topIoIdentityValid && result.topIoLayoutCountMatches;
        result.topIoCoordinateMatches = topIoCoordinatesValid && result.topIoLayoutCountMatches;

        if (result.schemaVersionValue != QStringLiteral("phase9c3_mvp"))
        {
            result.failedStage = QStringLiteral("awm_schematic_parse");
            result.failureReason = QStringLiteral("schema_version_unsupported");

            return result;
        }

        if (!result.componentLayoutCountMatches)
        {
            result.failedStage = QStringLiteral("component_layout_verification");
            result.failureReason = QStringLiteral("component_layout_count_mismatch");

            return result;
        }

        if (!result.componentIdentityMatches)
        {
            result.failedStage = QStringLiteral("component_layout_verification");
            result.failureReason = QStringLiteral("component_identity_mismatch");

            return result;
        }

        if (!result.componentCoordinateMatches)
        {
            result.failedStage = QStringLiteral("component_layout_verification");
            result.failureReason = QStringLiteral("component_coordinate_mismatch");

            return result;
        }

        if (!result.topIoLayoutCountMatches)
        {
            result.failedStage = QStringLiteral("top_io_layout_verification");
            result.failureReason = QStringLiteral("top_io_layout_count_mismatch");

            return result;
        }

        if (!result.topIoIdentityMatches)
        {
            result.failedStage = QStringLiteral("top_io_layout_verification");
            result.failureReason = QStringLiteral("top_io_identity_mismatch");

            return result;
        }

        if (!result.topIoCoordinateMatches)
        {
            result.failedStage = QStringLiteral("top_io_layout_verification");
            result.failureReason = QStringLiteral("top_io_coordinate_mismatch");

            return result;
        }

        if (result.routePersistence || result.deletePersistenceOpened)
        {
            result.failedStage = QStringLiteral("route_delete_absence_verification");
            result.failureReason = QStringLiteral("route_or_delete_persistence_detected");

            return result;
        }

        result.runtimeReconstructionAttempted = true;
        result.runtimeReconstructionDeferred = false;
        result.coordinateIntentComparisonDeferred = false;

        QHash<QString, QPointF> runtimeComponents;

        bool runtimeComponentIdentitiesValid = true;

        for (const SchematicAwmComponentLayoutWriteback& layout : runtimeLayoutSnapshot.componentLayouts)
        {
            const QString componentInstanceId = layout.componentInstanceId.trimmed();

            if (componentInstanceId.isEmpty() || runtimeComponents.contains(componentInstanceId))
            {
                runtimeComponentIdentitiesValid = false;
            }

            runtimeComponents.insert(componentInstanceId, layout.position);
        }
        
        result.componentRuntimeItemCount = runtimeComponents.size();

        QHash<QString, QPointF> runtimeTopIos;
        
        bool runtimeTopIoIdentitiesValid = true;

        for (const SchematicAwmTopIoLayoutWriteback& layout : runtimeLayoutSnapshot.topIoLayouts)
        {
            const QString topIoId = topIoIdentityKey(layout.ownerDesignId, layout.busInterfaceName);

            if (layout.busInterfaceName.trimmed().isEmpty() || runtimeTopIos.contains(topIoId))
            {
                runtimeTopIoIdentitiesValid = false;
            }

            runtimeTopIos.insert(topIoId, layout.position);
        }

        result.topIoRuntimeItemCount = runtimeTopIos.size();

        bool componentRuntimeCoordinatesValid =
            runtimeComponentIdentitiesValid &&
            result.componentRuntimeItemCount == result.componentLayoutReloadedCount;

        for (auto it = reloadedComponents.constBegin(); it != reloadedComponents.constEnd(); ++it)
        {
            if (!runtimeComponents.contains(it.key()))
            {
                runtimeComponentIdentitiesValid = false;
                componentRuntimeCoordinatesValid = false;

                continue;
            }

            componentRuntimeCoordinatesValid =
                componentRuntimeCoordinatesValid &&
                coordinatesMatch(it.value().x, it.value().y, runtimeComponents.value(it.key()));
        }

        bool topIoRuntimeCoordinatesValid = runtimeTopIoIdentitiesValid && result.topIoRuntimeItemCount == result.topIoLayoutReloadedCount;
        
        for (auto it = reloadedTopIos.constBegin(); it != reloadedTopIos.constEnd(); ++it)
        {
            if (!runtimeTopIos.contains(it.key()))
            {
                runtimeTopIoIdentitiesValid = false;
                topIoRuntimeCoordinatesValid = false;

                ++result.topIoMismatchCount;

                if (result.firstTopIoMismatchIdentity.isEmpty())
                {
                    result.firstTopIoMismatchIdentity = it.key().section(QLatin1Char('|'), 1);
                    result.firstTopIoExpectedX = it.value().x;
                    result.firstTopIoExpectedY = it.value().y;
                    result.firstTopIoRuntimeX = 0.0;
                    result.firstTopIoRuntimeY = 0.0;
                    result.firstTopIoDeltaX = 0.0 - it.value().x;
                    result.firstTopIoDeltaY = 0.0 - it.value().y;
                }

                continue;
            }

            const QPointF runtimePosition = runtimeTopIos.value(it.key());

            const bool topIoCoordinateMatches = coordinatesMatch(it.value().x, it.value().y, runtimePosition);

            if (!topIoCoordinateMatches)
            {
                ++result.topIoMismatchCount;

                if (result.firstTopIoMismatchIdentity.isEmpty())
                {
                    result.firstTopIoMismatchIdentity = it.key().section(QLatin1Char('|'), 1);
                    result.firstTopIoExpectedX = it.value().x;
                    result.firstTopIoExpectedY = it.value().y;
                    result.firstTopIoRuntimeX = runtimePosition.x();
                    result.firstTopIoRuntimeY = runtimePosition.y();
                    result.firstTopIoDeltaX = runtimePosition.x() - it.value().x;
                    result.firstTopIoDeltaY = runtimePosition.y() - it.value().y;
                }
            }

            topIoRuntimeCoordinatesValid = topIoRuntimeCoordinatesValid && topIoCoordinateMatches;
        }

        result.componentRuntimeIdentityMatches = runtimeComponentIdentitiesValid && result.componentRuntimeItemCount == result.componentLayoutReloadedCount;
        result.componentRuntimeCoordinateMatches = result.componentRuntimeIdentityMatches && componentRuntimeCoordinatesValid;
        result.componentLayoutComparedToRuntime = result.componentRuntimeIdentityMatches && result.componentRuntimeCoordinateMatches;

        result.topIoRuntimeIdentityMatches = runtimeTopIoIdentitiesValid && result.topIoRuntimeItemCount == result.topIoLayoutReloadedCount;
        result.topIoRuntimeCoordinateMatches = result.topIoRuntimeIdentityMatches && topIoRuntimeCoordinatesValid;
        result.topIoLayoutComparedToRuntime = result.topIoRuntimeIdentityMatches && result.topIoRuntimeCoordinateMatches;

        result.componentCoordinateMatches = result.componentCoordinateMatches && result.componentRuntimeCoordinateMatches;
        result.topIoCoordinateMatches = result.topIoCoordinateMatches && result.topIoRuntimeCoordinateMatches;
        result.runtimeLayoutMeaningCompared = result.componentLayoutComparedToRuntime && result.topIoLayoutComparedToRuntime;
        result.runtimeLayoutMeaningPassed = result.runtimeLayoutMeaningCompared;
        result.runtimeReconstructionPassed = result.runtimeLayoutMeaningPassed;

        if (!result.componentLayoutComparedToRuntime)
        {
            result.failedStage = QStringLiteral("component_runtime_layout_meaning");
            result.failureReason = QStringLiteral("component_runtime_layout_mismatch");

            return result;
        }
        if (!result.topIoLayoutComparedToRuntime)
        {
            result.failedStage = QStringLiteral("top_io_runtime_layout_meaning");
            result.failureReason = QStringLiteral("top_io_runtime_layout_mismatch");

            return result;
        }

        result.failedStage = QStringLiteral("none");
        result.failureReason = QStringLiteral("none");

        return result;
    }
}
