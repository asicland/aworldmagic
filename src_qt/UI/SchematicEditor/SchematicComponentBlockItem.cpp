#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>

#include <UI/SchematicEditor/SchematicIdentityRole.h>



namespace AL_UI
{
    namespace
    {
        const qreal kPhase8DMaxBusInterfaceLabelDisplayWidth = 180.0;

        //void logPhase8DAutoGeometryScopeReady()
        //{
        //    qInfo("PHASE8D_AUTO_GEOMETRY_SCOPE_READY "
        //        "manualResizeAllowed=false "
        //        "resizeHandleOpened=false "
        //        "componentResizeOpened=false "
        //        "topIoResizeOpened=false "
        //        "runtimeDisplayGeometryOnly=true");
        //}

        //void logPhase8DComponentAutoGeometryReady()
        //{
        //    qInfo("PHASE8D_COMPONENT_AUTO_GEOMETRY_READY "
        //        "componentBlockAutoGeometry=true "
        //        "busInterfaceCountAffectsHeight=true "
        //        "labelWidthCapEnabled=true "
        //        "topIoAutoGeometryChanged=false");
        //}

        //void logPhase8DLabelElidePolicyReady()
        //{
        //    qInfo("PHASE8D_LABEL_ELIDE_POLICY_READY "
        //        "labelElideMode=middle "
        //        "identityMutation=false "
        //        "busInterfaceIdentityMutation=false "
        //        "componentIdentityMutation=false");
        //}

        //void logPhase8DLabelWidthCapPolicy()
        //{
        //    qInfo() << "PHASE8D_LABEL_WIDTH_CAP_POLICY"
        //        << "labelWidthCap=" << kPhase8DMaxBusInterfaceLabelDisplayWidth
        //        << "labelWidthCapUnit=px"
        //        << "elideMode=middle"
        //        << "manualResizeAllowed=false"
        //        << "resizeHandleOpened=false"
        //        << "runtimeDisplayGeometryOnly=true";
        //}

        //void logPhase8DBoundaryGuard()
        //{
        //    qInfo("PHASE8D_BOUNDARY_GUARD "
        //        "manualResizeAllowed=false "
        //        "resizeHandleOpened=false "
        //        "componentResizeOpened=false "
        //        "topIoResizeOpened=false "
        //        "sourceXmlMutation=false "
        //        "ipxactMutation=false "
        //        "saveMutation=false "
        //        "dirtyStateOpened=false "
        //        "reloadProductUxOpened=false "
        //        "undoMutation=false "
        //        "redoMutation=false "
        //        "qUndoStack=false "
        //        "qUndoCommand=false "
        //        "phase9PersistenceOpened=false "
        //        "manualRouteEdit=false "
        //        "wireRoutePersistence=false "
        //        "portManualPositioningOpened=false "
        //        "endpointManualPositioningOpened=false "
        //        "componentIdentityMutation=false "
        //        "busInterfaceIdentityMutation=false");
        //}
    }

    SchematicComponentBlockItem::SchematicComponentBlockItem(const QString& title,
        const QStringList& portNames,
        QGraphicsItem* parent)
        : QGraphicsItem(parent)
        , title_(title.isEmpty() ? defaultTitle() : title)
        , portNames_(portNames.isEmpty() ? initialPortNames() : portNames)
        , portProjectionSpecs_()
        , ports_()
        , boundingRect_(0.0, 0.0, 100.0, 100.0)
        , titleRenderer_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
        , abnormalVisualState_(false)
        , abnormalVisualErrorCode_()
    {
        setAcceptedMouseButtons(Qt::NoButton);
        setAcceptHoverEvents(false);
        setFlag(QGraphicsItem::ItemIsSelectable, false);
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setZValue(1.0);
        setIdentityKind(SchematicIdentityRole::ComponentBlock);

        rebuildGeometry();
    }

    SchematicComponentBlockItem::SchematicComponentBlockItem(
        const QString& title,
        const QList<SchematicComponentBlockItem::PortProjectionSpec>& portProjections,
        QGraphicsItem* parent)
        : QGraphicsItem(parent)
        , title_(title.isEmpty() ? defaultTitle() : title)
        , portNames_()
        , portProjectionSpecs_(portProjections)
        , ports_()
        , boundingRect_(0.0, 0.0, 100.0, 100.0)
        , titleRenderer_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
        , abnormalVisualState_(false)
        , abnormalVisualErrorCode_()
    {
        for (const PortProjectionSpec& projection : portProjectionSpecs_)
        {
            portNames_.append(projection.label);
        }

        if (portNames_.isEmpty())
        {
            portNames_ = initialPortNames();
        }

        setAcceptedMouseButtons(Qt::NoButton);
        setAcceptHoverEvents(false);
        setFlag(QGraphicsItem::ItemIsSelectable, false);
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setZValue(1.0);
        setIdentityKind(SchematicIdentityRole::ComponentBlock);

        //logPhase8DAutoGeometryScopeReady();
        //logPhase8DComponentAutoGeometryReady();
        //logPhase8DLabelElidePolicyReady();
        //logPhase8DLabelWidthCapPolicy();
        //logPhase8DBoundaryGuard();

        rebuildGeometry();
    }

    SchematicComponentBlockItem::~SchematicComponentBlockItem()
    {

    }

    QRectF SchematicComponentBlockItem::boundingRect() const
    {
        return boundingRect_;
    }

    void SchematicComponentBlockItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
    {
        Q_UNUSED(option)
        Q_UNUSED(widget)
        
        if (painter == nullptr)
        {
            return;
        }

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        painter->setPen(QPen(frameColor(), 1.2));
        painter->setBrush(bodyColor());
        painter->drawRoundedRect(boundingRect_, 4.0, 4.0);

        const QRectF titleRect(0.0, 0.0, boundingRect_.width(), titleRenderer_.titleHeight());

        titleRenderer_.paintTitleBand(
            painter,
            titleRect,
            title_,
            titleBandColor(),
            colorProfile_.blockLabel);

        if (abnormalVisualState_)
        {
            painter->setPen(Qt::NoPen);

            QColor errorFill = colorProfile_.errorBlockBackground;
            errorFill.setAlpha(qMin(errorFill.alpha(), 72));

            painter->setBrush(errorFill);
            painter->drawRoundedRect(boundingRect_.adjusted(1.5, 1.5, -1.5, -1.5), 4.0, 4.0);

            QPen abnormalPen(colorProfile_.errorBlockBackground, 2.6);
            abnormalPen.setCosmetic(true);

            painter->setPen(abnormalPen);
            painter->setBrush(Qt::NoBrush);
            painter->drawRoundedRect(boundingRect_.adjusted(1.5, 1.5, -1.5, -1.5), 4.0, 4.0);
        }

        painter->restore();
    }

    QString SchematicComponentBlockItem::title() const
    {
        return title_;
    }

    QRectF SchematicComponentBlockItem::blockRect() const
    {
        return boundingRect_;
    }

    QList<SchematicPortItem*> SchematicComponentBlockItem::portItems() const
    {
        return ports_;
    }

    void SchematicComponentBlockItem::setComponentInstanceId(const QString& componentInstanceId)
    {
        const QString normalized = componentInstanceId.trimmed();

        setData(SchematicIdentityRole::ComponentInstanceIdRole, normalized);

        for (int i = 0; i < ports_.size() && i < portProjectionSpecs_.size(); ++i)
        {
            SchematicPortItem* port = ports_.at(i);

            if (port != nullptr)
            {
                const PortProjectionSpec projection = portProjectionSpecs_.at(i);

                port->setCanonicalIdentity(
                    normalized,
                    projection.connectorId,
                    projection.interfacePath);
            }
        }

        //qInfo() << "[PHASE5_1][IDENTITY_ROLE_SET]"
        //    << "kind=ComponentBlock"
        //    << "componentInstanceId=" << normalized;

        rebuildGeometry();
    }

    QString SchematicComponentBlockItem::componentInstanceId() const
    {
        return data(SchematicIdentityRole::ComponentInstanceIdRole).toString().trimmed();
    }

    QList<SchematicComponentBlockItem::PortProjectionSpec> SchematicComponentBlockItem::portProjectionSpecs() const
    {
        return portProjectionSpecs_;
    }

    void SchematicComponentBlockItem::setAbnormalVisualState(bool enabled, const QString& errorCode)
    {
        const QString normalizedErrorCode = errorCode.trimmed();

        if (abnormalVisualState_ == enabled && abnormalVisualErrorCode_ == normalizedErrorCode)
        {
            return;
        }

        abnormalVisualState_ = enabled;
        abnormalVisualErrorCode_ = enabled ? normalizedErrorCode : QString();

        update();
    }

    void SchematicComponentBlockItem::clearAbnormalVisualState()
    {
        setAbnormalVisualState(false);
    }

    bool SchematicComponentBlockItem::hasAbnormalVisualState() const
    {
        return abnormalVisualState_;
    }

    QString SchematicComponentBlockItem::abnormalVisualErrorCode() const
    {
        return abnormalVisualErrorCode_;
    }

    void SchematicComponentBlockItem::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        for (SchematicPortItem* port : ports_)
        {
            if (port != nullptr)
            {
                port->setDesignDiagramColorProfile(colorProfile_);
            }
        }

        update();
    }

    QString SchematicComponentBlockItem::defaultTitle() const
    {
        return QStringLiteral("Component Block");
    }

    QColor SchematicComponentBlockItem::frameColor() const
    {
        return colorProfile_.blockOutline;
    }

    QColor SchematicComponentBlockItem::bodyColor() const
    {
        return colorProfile_.blockBackground;
    }

    QColor SchematicComponentBlockItem::titleBandColor() const
    {
        return colorProfile_.blockTitleBand;
    }

    QStringList SchematicComponentBlockItem::initialPortNames() const
    {
        QStringList defaults;
        defaults << QStringLiteral("S_AXI_CONTROL")
            << QStringLiteral("M_AXI_DATA")
            << QStringLiteral("irq_output")
            << QStringLiteral("clk_core")
            << QStringLiteral("rstn_peripheral");

        return defaults;
    }
    SchematicPortItem::VisualMode SchematicComponentBlockItem::portModeForIndex(int index) const
    {
        if (index >= 0 && index < portProjectionSpecs_.size())
        {
            return portProjectionSpecs_.at(index).mode;
        }

        // Fallback only: this index pattern is not IP-XACT projection data.
        //qInfo() << "PHASE6_CDE_PORT_PROJECTION_FALLBACK_USED"
        //    << "reason=missing-mode"
        //    << "portIndex=" << index
        //    << "componentInstanceId=" << componentInstanceId();

        switch (index % 3)
        {
        case 0:
            return SchematicPortItem::ModeMaster;
        case 1:
            return SchematicPortItem::ModeSlave;
        case 2:
        default:
            return SchematicPortItem::ModeSystem;
        }
    }

    SchematicPortItem::VisualDirection SchematicComponentBlockItem::portDirectionForIndex(int index) const
    {
        if (index >= 0 && index < portProjectionSpecs_.size())
        {
            return portProjectionSpecs_.at(index).direction;
        }

        // Fallback only: this index pattern is not IP-XACT projection data.
        //qInfo() << "PHASE6_CDE_PORT_PROJECTION_FALLBACK_USED"
        //    << "reason=missing-direction"
        //    << "portIndex=" << index
        //    << "componentInstanceId=" << componentInstanceId();

        switch (index % 3)
        {
        case 0:
            return SchematicPortItem::DirectionIn;
        case 1:
            return SchematicPortItem::DirectionOut;
        case 2:
        default:
            return SchematicPortItem::DirectionInOut;
        }
    }

    bool SchematicComponentBlockItem::reversePortOrientation() const
    {
        return false;
    }

    void SchematicComponentBlockItem::rebuildGeometry()
    {
        ensurePorts();

        const qreal blockWidthBefore = boundingRect_.width();

        prepareGeometryChange();

        const GeometryMetrics metrics = computeMetrics();

        boundingRect_ = QRectF(0.0, 0.0, metrics.width, metrics.height);

        layoutPorts(metrics);

        update();

        const QString normalizedComponentInstanceId = componentInstanceId();

        if (!normalizedComponentInstanceId.isEmpty() && !portProjectionSpecs_.isEmpty())
        {
            int visiblePortCount = 0;

            for (SchematicPortItem* port : ports_)
            {
                if (port != nullptr && port->isVisible())
                {
                    ++visiblePortCount;
                }
            }

            //qInfo() << "PHASE8D_AUTO_GEOMETRY_APPLIED"
            //    << "componentInstanceId=" << normalizedComponentInstanceId
            //    << "visiblePortCount=" << visiblePortCount
            //    << "blockWidthBefore=" << blockWidthBefore
            //    << "blockWidthAfter=" << boundingRect_.width()
            //    << "blockHeight=" << boundingRect_.height()
            //    << "labelWidthCap=" << kPhase8DMaxBusInterfaceLabelDisplayWidth
            //    << "runtimeDisplayGeometryOnly=true"
            //    << "sourceXmlMutation=false";
        }
    }

    void SchematicComponentBlockItem::setIdentityKind(int kind)
    {
        setData(SchematicIdentityRole::KindRole, kind);

        //qInfo() << "[PHASE5_1][IDENTITY_ROLE_SET]"
        //    << "kindRole=" << kind;
    }

    SchematicComponentBlockItem::GeometryMetrics SchematicComponentBlockItem::computeMetrics() const
    {
        GeometryMetrics metrics;
        metrics.titleHeight = titleRenderer_.titleHeight();
        metrics.rowHeight = 24.0;
        metrics.outerPadding = 12.0;
        metrics.columnGap = 24.0;
        metrics.portZoneTop = metrics.titleHeight + 14.0;
        metrics.bodyTop = metrics.titleHeight;

        qreal leftLabelMax = 0.0;
        qreal rightLabelMax = 0.0;

        int leftCount = 0;
        int rightCount = 0;

        for (int i = 0; i < ports_.size(); ++i)
        {
            SchematicPortItem* port = ports_.at(i);

            if (port == nullptr || !port->isVisible())
            {
                continue;
            }

            qreal labelWidth = port->preferredLabelWidth();

            if (!portProjectionSpecs_.isEmpty() && isBusInterfaceProjection(i))
            {
                labelWidth = qMin(labelWidth, kPhase8DMaxBusInterfaceLabelDisplayWidth);
            }

            if ((i % 2) == 0)
            {
                ++leftCount;

                if (labelWidth > leftLabelMax)
                {
                    leftLabelMax = labelWidth;
                }
            }
            else
            {
                ++rightCount;

                if (labelWidth > rightLabelMax)
                {
                    rightLabelMax = labelWidth;
                }
            }
        }

        const qreal minColumnLabelWidth = 92.0;

        metrics.leftColumnWidth = qMax(minColumnLabelWidth, leftLabelMax);
        metrics.rightColumnWidth = qMax(minColumnLabelWidth, rightLabelMax);

        const qreal leftTotal = metrics.leftColumnWidth + 14.0;
        const qreal rightTotal = metrics.rightColumnWidth + 14.0;
        const qreal minTitleWidth = titleRenderer_.minimumTitleWidth(title_);
        const qreal computedWidth = (metrics.outerPadding * 2.0) + leftTotal + metrics.columnGap + rightTotal;

        metrics.width = qMax(minTitleWidth + (metrics.outerPadding * 2.0), computedWidth);

        const int rowCount = qMax(leftCount, rightCount);

        const qreal portZoneHeight = qMax<qreal>(56.0, rowCount * metrics.rowHeight);

        metrics.height = metrics.portZoneTop + portZoneHeight + metrics.outerPadding;

        return metrics;
    }

    void SchematicComponentBlockItem::ensurePorts()
    {
        while (ports_.size() < portNames_.size())
        {
            const int index = ports_.size();

            SchematicPortItem* port =
                new SchematicPortItem(
                    portNames_.at(index), ((index % 2) == 0) ? SchematicPortItem::SideLeft : SchematicPortItem::SideRight,
                    index,
                    portModeForIndex(index),
                    portDirectionForIndex(index),
                    reversePortOrientation(),
                    this);

            port->setDesignDiagramColorProfile(colorProfile_);

            if (index >= 0 && index < portProjectionSpecs_.size())
            {
                const PortProjectionSpec projection = portProjectionSpecs_.at(index);

                port->setCanonicalIdentity(componentInstanceId(), projection.connectorId, projection.interfacePath);
                port->setVisible(isBusInterfaceProjection(index));
            }

            ports_.append(port);
        }
    }

    void SchematicComponentBlockItem::layoutPorts(const GeometryMetrics& metrics)
    {
        int leftRow = 0;
        int rightRow = 0;

        bool labelDisplaySampleEmitted = false;

        for (int i = 0; i < ports_.size(); ++i)
        {
            SchematicPortItem* port = ports_.at(i);

            if (port == nullptr)
            {
                continue;
            }

            if (!port->isVisible())
            {
                continue;
            }

            if ((i % 2) == 0)
            {
                const qreal availableLabelWidth = metrics.leftColumnWidth;

                port->setAvailableLabelWidth(availableLabelWidth);
                port->setVisualOrigin(QPointF(metrics.outerPadding, metrics.portZoneTop + (leftRow * metrics.rowHeight)));

                ++leftRow;
            }
            else
            {
                const qreal x = metrics.width - metrics.outerPadding - (metrics.rightColumnWidth + 14.0);
                const qreal availableLabelWidth = metrics.rightColumnWidth;

                port->setAvailableLabelWidth(availableLabelWidth);
                port->setVisualOrigin(QPointF(x,  metrics.portZoneTop + (rightRow * metrics.rowHeight)));

                ++rightRow;
            }

            const QString normalizedComponentInstanceId = componentInstanceId();

            const bool busInterfaceProjection = !portProjectionSpecs_.isEmpty() && isBusInterfaceProjection(i);

            const QString originalLabel = port->fullLabel();
            const QString displayLabel = port->elidedLabel();

            const qreal preferredLabelWidth = port->preferredLabelWidth();
            const qreal availableLabelWidth = ((i % 2) == 0) ? metrics.leftColumnWidth : metrics.rightColumnWidth;

            //if (!normalizedComponentInstanceId.isEmpty() && busInterfaceProjection && originalLabel != displayLabel)
            //{
            //    qInfo() << "PHASE8D_LABEL_ELIDED"
            //        << "componentInstanceId=" << normalizedComponentInstanceId
            //        << "originalLabel=" << originalLabel
            //        << "displayLabel=" << displayLabel
            //        << "originalLabelLength=" << originalLabel.length()
            //        << "displayLabelLength=" << displayLabel.length()
            //        << "preferredLabelWidth=" << preferredLabelWidth
            //        << "availableLabelWidth=" << availableLabelWidth
            //        << "labelWidthCap=" << kPhase8DMaxBusInterfaceLabelDisplayWidth
            //        << "displayLabelElided=true"
            //        << "elideMode=middle"
            //        << "identityMutation=false"
            //        << "busInterfaceIdentityMutation=false"
            //        << "componentIdentityMutation=false";
            //}
            //else if (!labelDisplaySampleEmitted && !normalizedComponentInstanceId.isEmpty() && busInterfaceProjection && originalLabel == displayLabel)
            if (!labelDisplaySampleEmitted && !normalizedComponentInstanceId.isEmpty() && busInterfaceProjection && originalLabel == displayLabel)
            {
                //qInfo() << "PHASE8D_LABEL_DISPLAY_SAMPLE"
                //    << "componentInstanceId=" << normalizedComponentInstanceId
                //    << "originalLabel=" << originalLabel
                //    << "displayLabel=" << displayLabel
                //    << "preferredLabelWidth=" << preferredLabelWidth
                //    << "availableLabelWidth=" << availableLabelWidth
                //    << "labelWidthCap=" << kPhase8DMaxBusInterfaceLabelDisplayWidth
                //    << "displayLabelElided=false"
                //    << "elideMode=middle"
                //    << "identityMutation=false"
                //    << "busInterfaceIdentityMutation=false"
                //    << "componentIdentityMutation=false";

                labelDisplaySampleEmitted = true;
            }
        }
    }

    bool SchematicComponentBlockItem::isBusInterfaceProjection(int index) const
    {
        if (index < 0 || index >= portProjectionSpecs_.size())
        {
            return true;
        }

        return portProjectionSpecs_.at(index).interfacePath.contains(QStringLiteral("/busInterface/"));
    }
}
