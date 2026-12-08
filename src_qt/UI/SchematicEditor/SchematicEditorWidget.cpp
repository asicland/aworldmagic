#include <UI/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <UI/SchematicEditor/SchematicEditorWidget.h>

#include <UI/Common/ComponentItemAutoConnector/AutoConnectorItem.h>
#include <UI/Common/ComponentItemAutoConnector/ComponentItemAutoConnector.h>

#include <UI/Common/DesignDetailView.h>

#include <UI/Common/graphicsItems/ComponentItem.h>
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <UI/Common/graphicsItems/ConnectionUndoCommands.h>
#include <UI/Common/graphicsItems/CommonGraphicsUndoCommands.h>
#include <UI/Common/graphicsItems/GraphicsColumn.h>
#include <UI/Common/graphicsItems/GraphicsColumnLayout.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>

#include <UI/Common/ComponentItemAutoConnector/BusInterfaceListFiller.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalBusInterfaceTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortItemMatcher.h>
#include <UI/Common/ComponentItemAutoConnector/HierarchicalPortTableAutoConnector.h>
#include <UI/Common/ComponentItemAutoConnector/PortListFiller.h>

#include <UI/HWDesign/AdHocConnectionItem.h>
#include <UI/HWDesign/HWConnection.h>

#include <UI/HWDesign/undoCommands/AdHocVisibilityChangeCommand.h>
#include <UI/HWDesign/undoCommands/TopAdHocVisibilityChangeCommand.h>

#include <UI/SchematicEditor/SchematicComponentBlockItem.h>
#include <UI/SchematicEditor/SchematicDesignAbnormalValidator.h>
#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileStore.h>
#include <UI/SchematicEditor/SchematicDesignDiagramColorProfileTestDialog.h>
#include <UI/SchematicEditor/SchematicEditorHostView.h>
#include <UI/SchematicEditor/SchematicEditorScene.h>

#include <UI/SchematicEditor/SchematicEditorSidePanel/SchematicEditorSidePanel.h>



namespace AL_UI
{
    const QString SchematicEditorWidget::kComponentInstanceEditorId = QStringLiteral("componentInstance");
    const QString SchematicEditorWidget::kConnectionEditorId = QStringLiteral("connection");

    SchematicEditorWidget::SchematicEditorWidget(QWidget* parent)
        : TabDocument(parent,
            DOC_ZOOM_SUPPORT |
            DOC_DRAW_MODE_SUPPORT |
            DOC_PRINT_SUPPORT |
            DOC_PROTECTION_SUPPORT,
            30,
            300)
        , mainLayout_(nullptr)
        , designDetailView_(nullptr)
        , dl1OpenContext_()
        , abnormalValidationResult_()
        , editorSidePanel_(nullptr)
        , schematicComponentInstanceEditor_(nullptr)
        , schematicConnectionEditor_(nullptr)
        , colorProfile_(SchematicDesignDiagramColorProfileStore::loadOrDefault())
    {
        supportedWindows_ |= TabDocument::VENDOREXTENSIONWINDOW;
        // Changed: 05.10.2026 — Schematic editor is a project schematic.
        whatWindowIsThis_ = TabDocument::PROJECT_DESIGN_SCHEMATIC;

        setDocumentName(QStringLiteral("Schematic Editor"));
        setDocumentType(QStringLiteral("Diagram"));

        initializeBaseLayout();

        //logPhase9C5ScopeReady();
    }

    SchematicEditorWidget::~SchematicEditorWidget()
    {

    }

    VLNV SchematicEditorWidget::getIdentifyingVLNV() const
    {
        return dl1OpenContext_.componentVlnv;
    }

    //-----
    // Function: SchematicEditorWidget::DocumentXmlPath()
    // Date: 19.10.2026
    // Component XML that opened this schematic, for the tab clipboard menu.
    //-----
    QString SchematicEditorWidget::DocumentXmlPath() const
    {
        if (dl1OpenContext_.projectLibrary == nullptr)
        {
            return QString();
        }

        // Identifying VLNV is the opened component. Added: 19.10.2026
        VLNV const vlnv = getIdentifyingVLNV();
        if (!vlnv.isValid())
        {
            return QString();
        }

        return dl1OpenContext_.projectLibrary->getPath(vlnv);
    }

    void SchematicEditorWidget::setDl1OpenContext(const SchematicDl1OpenContext& context)
    {
        dl1OpenContext_ = context;
    }

    void SchematicEditorWidget::initializeBaseLayout()
    {
        mainLayout_ = new QHBoxLayout(this);
        mainLayout_->setSpacing(0);
        mainLayout_->setContentsMargins(0, 0, 0, 0);

        setLayout(mainLayout_);
    }

    void SchematicEditorWidget::applyDesignDiagramColorProfile()
    {
        if (designDetailView_ != nullptr)
        {
            designDetailView_->setDesignDiagramColorProfile(colorProfile_);
        }
    }

    void SchematicEditorWidget::setColorDesignDiagramEditorBG(QColor color)
    {
        colorProfile_.editorBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramToolBoxBG(QColor color)
    {
        colorProfile_.toolboxBackground = color;
        colorProfile_.toolboxPanelBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramBlockBG(QColor color)
    {
        colorProfile_.blockBackground = color;
        colorProfile_.topIoBlockBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoMasterBG(QColor color)
    {
        colorProfile_.ioMasterBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoSlaveBG(QColor color)
    {
        colorProfile_.ioSlaveBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoSystemBG(QColor color)
    {
        colorProfile_.ioSystemBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramBlockOL(QColor color)
    {
        colorProfile_.blockOutline = color;
        colorProfile_.topIoBlockOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoOL(QColor color)
    {
        colorProfile_.ioOutline = color;
        colorProfile_.ioSlaveOutline = color;
        colorProfile_.ioSystemOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramWireOL(QColor color)
    {
        colorProfile_.wireOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramBlockLabel(QColor color)
    {
        colorProfile_.blockLabel = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoLabel(QColor color)
    {
        colorProfile_.ioLabel = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramBlockHighOL(QColor color)
    {
        colorProfile_.blockHighlightOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramIoHighOL(QColor color)
    {
        colorProfile_.ioHighlightOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramWireHighOL(QColor color)
    {
        colorProfile_.wireHighlightOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramWireClockHighOL(QColor color)
    {
        colorProfile_.wireClockHighlightOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramWireResetHighOL(QColor color)
    {
        colorProfile_.wireResetHighlightOutline = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramErrorBlockBG(QColor color)
    {
        colorProfile_.errorBlockBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramErrorIoBG(QColor color)
    {
        colorProfile_.errorIoBackground = color;

        applyDesignDiagramColorProfile();
    }

    void SchematicEditorWidget::setColorDesignDiagramErrorWireOL(QColor color)
    {
        colorProfile_.errorWireOutline = color;

        applyDesignDiagramColorProfile();
    }

    const SchematicDesignDiagramColorProfile& SchematicEditorWidget::designDiagramColorProfile() const
    {
        return colorProfile_;
    }

    void SchematicEditorWidget::setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;

        applyDesignDiagramColorProfile();
    }

    bool SchematicEditorWidget::initializeEditorDocument()
    {
        if (designDetailView_ != nullptr)
        {
            return true;
        }

        runPreOpenAbnormalValidation();

        if (!handlePreOpenAbnormalDecision())
        {
            return false;
        }

        designDetailView_ = new DesignDetailView(this);

        if (designDetailView_ == nullptr)
        {
            return false;
        }

        designDetailView_->setDesignDiagramColorProfile(colorProfile_);
        designDetailView_->setDl1OpenContext(dl1OpenContext_);

        if (abnormalValidationResult_.hasIssues() && abnormalValidationResult_.openAllowed)
        {
            designDetailView_->setIgnoredAbnormalIssues(abnormalValidationResult_.issues);
        }

        connect(designDetailView_,
            SIGNAL(ignoredAbnormalOverlaySummary(int, int, int)),
            this,
            SLOT(handleIgnoredAbnormalOverlaySummary(int, int, int)),
            Qt::UniqueConnection);

        if (!designDetailView_->initializeDesignDiagramView())
        {
            delete designDetailView_;
            designDetailView_ = nullptr;

            return false;
        }

        connect(designDetailView_, SIGNAL(schematicLayoutDirtyIntent(QString)),
            this, SLOT(markSchematicLayoutDirty(QString)), Qt::UniqueConnection);

        connect(designDetailView_,
            SIGNAL(signalActionDesignDiagramBlockOpened(const VLNV&)),
            this,
            SLOT(handleBlockShortcutSignalForLog(const VLNV&)),
            Qt::UniqueConnection);

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView != nullptr)
        {
            connect(hostView,
                SIGNAL(requestGenerateVerilog()),
                this,
                SLOT(requestGenerateVerilogSignalLogOnly()),
                Qt::UniqueConnection);

            connect(hostView,
                SIGNAL(requestGenerateVerilog()),
                this,
                SLOT(onRequestGenerateVerilog()),
                Qt::UniqueConnection);

            connect(hostView,
                SIGNAL(requestOpenPreference()),
                this,
                SLOT(onRequestOpenPreference()),
                Qt::UniqueConnection);

            if (hostView->editorScene() != nullptr)
            {
                connect(hostView->editorScene(),
                    &SchematicEditorScene::signalActionDesignDiagramToolAutoConnector,
                    this,
                    &SchematicEditorWidget::handleAutoConnectorSignalForLog,
                    Qt::UniqueConnection);

                connect(
                    hostView->editorScene(),
                    &SchematicEditorScene::schematicAutoConnectorRequested,
                    this,
                    &SchematicEditorWidget::openSchematicAutoConnector,
                    Qt::UniqueConnection);

                connect(hostView->editorScene(),
                    SIGNAL(connectToAutoConnectorProbeNotice(QString)),
                    this,
                    SIGNAL(AwmSignal::GetInst()->signalLogApp(QString);),
                    Qt::UniqueConnection);
            }
        }

        //qInfo("AWM005_BLOCK_SHORTCUT_WIDGET_RELAY_READY "
        //    "signalName=signalActionDesignDiagramBlockOpened "
        //    "actualWindowOpen=false "
        //    "tabCreation=false");

        //mainLayout_->addWidget(designDetailView_);



        // DEV TEST FEATURE
        //schematicComponentInstanceEditor_ = new SchematicComponentInstanceEditor(this);
        //schematicComponentInstanceEditor_->hide();
        //schematicComponentInstanceEditor_->raise();

        editorSidePanel_ = new SchematicEditorSidePanel(this);

        if (editorSidePanel_ == nullptr)
        {
            return false;
        }

        schematicComponentInstanceEditor_ = new SchematicComponentInstanceEditor(editorSidePanel_);

        if (schematicComponentInstanceEditor_ == nullptr)
        {
            return false;
        }

        schematicComponentInstanceEditorId_ = kComponentInstanceEditorId;

        editorSidePanel_->addEditor(schematicComponentInstanceEditorId_, tr("Instance Editor"), schematicComponentInstanceEditor_);

        schematicConnectionEditor_ = new SchematicConnectionEditor(editorSidePanel_);

        if (schematicConnectionEditor_ == nullptr)
        {
            return false;
        }

        schematicConnectionEditorId_ = kConnectionEditorId;

        editorSidePanel_->addEditor(schematicConnectionEditorId_, tr("Connection Editor"), schematicConnectionEditor_);

        mainLayout_->addWidget(designDetailView_, 1);
        mainLayout_->addWidget(editorSidePanel_, 0);

        connect(
            schematicComponentInstanceEditor_,
            &SchematicComponentInstanceEditor::closeRequested,
            this,
            &SchematicEditorWidget::onComponentInstanceEditorCloseRequested,
            Qt::UniqueConnection);

        connect(
            schematicComponentInstanceEditor_,
            &SchematicComponentInstanceEditor::componentInstanceParameterChanged,
            this,
            &SchematicEditorWidget::onComponentInstanceParameterChanged,
            Qt::UniqueConnection);

        connect(
            schematicConnectionEditor_,
            &SchematicConnectionEditor::closeRequested,
            this,
            &SchematicEditorWidget::onSchematicConnectionEditorCloseRequested,
            Qt::UniqueConnection);

        if (hostView != nullptr && hostView->editorScene() != nullptr)
        {
            SchematicEditorScene* scene = hostView->editorScene();

            connect(
                scene,
                &SchematicEditorScene::componentInstanceSelected,
                this,
                &SchematicEditorWidget::onComponentInstanceSelected,
                Qt::UniqueConnection);

            connect(
                scene,
                &SchematicEditorScene::componentInstanceSelectionCleared,
                this,
                &SchematicEditorWidget::onComponentInstanceSelectionCleared,
                Qt::UniqueConnection);

            connect(
                scene,
                &SchematicEditorScene::connectionSelected,
                this,
                &SchematicEditorWidget::onConnectionSelected,
                Qt::UniqueConnection);

            connect(
                scene,
                &SchematicEditorScene::connectionSelectionCleared,
                this,
                &SchematicEditorWidget::onConnectionSelectionCleared,
                Qt::UniqueConnection);
        }

        //connect(
        //    schematicComponentInstanceEditor_,
        //    &SchematicComponentInstanceEditor::closeRequested,
        //    this,
        //    &SchematicEditorWidget::clearSchematicComponentInstanceEditor,
        //    Qt::UniqueConnection);

        //connect(
        //    schematicComponentInstanceEditor_,
        //    &SchematicComponentInstanceEditor::componentInstanceParameterChanged,
        //    this,
        //    &SchematicEditorWidget::onComponentInstanceParameterChanged,
        //    Qt::UniqueConnection);

        return true;
    }

    void SchematicEditorWidget::onComponentInstanceSelected(const SchematicSelectionTargetRef& target)
    {
        if (!target.isValid() || target.kind() != SchematicSelectableKind::ComponentBlock)
        {
            clearSchematicComponentInstanceEditor();

            return;
        }

        const QString componentInstanceId = target.componentInstanceId().trimmed();

        if (componentInstanceId.isEmpty())
        {
            clearSchematicComponentInstanceEditor();

            return;
        }

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView == nullptr || hostView->editorScene() == nullptr)
        {
            clearSchematicComponentInstanceEditor();

            return;
        }

        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance;
        QSharedPointer<const AL_IPXACTModels::Component> component;

        const bool resolved = hostView->editorScene()-> resolveComponentInstance(componentInstanceId, componentInstance, component);

        if (!resolved)
        {
            clearSchematicComponentInstanceEditor();

            return;
        }

        showSchematicComponentInstanceEditor(target, componentInstance, component);
    }

    void SchematicEditorWidget::showSchematicComponentInstanceEditor(
        const SchematicSelectionTargetRef& target,
        QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
        QSharedPointer<const AL_IPXACTModels::Component> component)
    {
        if (schematicComponentInstanceEditor_ == nullptr)
        {
            return;
        }


        if (componentInstance.isNull() || component.isNull())
        {
            clearSchematicComponentInstanceEditor();

            return;
        }

        schematicComponentInstanceEditor_->setComponentInstance(componentInstance, component);

        //if (editorSidePanel_ != nullptr)
        //{
        //    editorSidePanel_->showEditor( schematicComponentInstanceEditorId_);
        //}

        Q_UNUSED(target);
    }

    void SchematicEditorWidget::onComponentInstanceSelectionCleared()
    {
        clearSchematicComponentInstanceEditor();
    }

    //void SchematicEditorWidget::resizeEvent(QResizeEvent* event)
    //{
    //    TabDocument::resizeEvent(event);

    //    if (schematicComponentInstanceEditor_ == nullptr)
    //    {
    //        return;
    //    }

    //    constexpr int editorWidth = 360;

    //    schematicComponentInstanceEditor_->setGeometry(width() - editorWidth, 0, editorWidth, height());
    //}

    void SchematicEditorWidget::clearSchematicComponentInstanceEditor()
    {
        if (schematicComponentInstanceEditor_ == nullptr)
        {
            return;
        }

        schematicComponentInstanceEditor_->clearComponentInstance();
    }

    void SchematicEditorWidget::onComponentInstanceEditorCloseRequested()
    {
        //clearSchematicComponentInstanceEditor();

        if (editorSidePanel_ != nullptr)
        {
            editorSidePanel_->hideEditorPanel();
        }
    }

    void SchematicEditorWidget::onComponentInstanceParameterChanged(const QString& componentInstanceId, const QString& parameterId, const QString& value)
    {
        const QString normalizedInstanceId = componentInstanceId.trimmed();
        const QString normalizedParameterId = parameterId.trimmed();

        if (normalizedInstanceId.isEmpty() || normalizedParameterId.isEmpty())
        {
            return;
        }

        //qInfo()
        //    << "[SCHEMATIC_INSTANCE_EDITOR]"
        //    << "parameterDirtyIntent"
        //    << "componentInstanceId="
        //    << normalizedInstanceId
        //    << "parameterId="
        //    << normalizedParameterId
        //    << "value="
        //    << value;

        markSchematicLayoutDirty(QStringLiteral("componentParameterChange"));
    }

    void SchematicEditorWidget::openSchematicAutoConnector(const SchematicAutoConnectorContext& context)
    {
        if (designDetailView_ == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | Design Detail View is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Design Detail View is not ready."));

            return;
        }

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | Editor Host View is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Editor Host View is not ready."));

            return;
        }

        SchematicEditorScene* scene = hostView->editorScene();

        if (scene == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector |  Editor Scene is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Editor Scene is not ready."));

            return;
        }

        SchematicAutoConnector dialog(scene, context, this);

        connect(
            &dialog,
            &SchematicAutoConnector::connectionRequestsReady,
            this,
            &SchematicEditorWidget::handleSchematicAutoConnectorRequests);

        //qInfo()
        //    << "[SCHEMATIC_AUTOCONNECTOR_DIALOG]"
        //    << "first="
        //    << context.firstTarget.canonicalId()
        //    << "second="
        //    << context.secondTarget.canonicalId();

        dialog.exec();
    }

    void SchematicEditorWidget::handleSchematicAutoConnectorRequests(const QVector<SchematicConnectionCreateRequest>& requests)
    {
        //qInfo()
        //    << "[SCHEMATIC_AUTOCONNECTOR_REQUESTS]"
        //    << "count="
        //    << requests.size();

        if (requests.isEmpty())
        {
            emit noticeMessage(QStringLiteral("Auto Connector | No connection selected."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | No connection selected."));

            return;
        }

        if (designDetailView_ == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | Design Detail View is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Design Detail View is not ready."));

            return;
        }

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | Editor Host View is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Editor Host View is not ready."));

            return;
        }

        SchematicEditorScene* scene = hostView->editorScene();

        if (scene == nullptr)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | Editor Scene is not ready."));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Auto Connector | Editor Scene is not ready."));

            return;
        }

        QStringList failureReasons;

        const int createdCount = scene->applyAutoConnectorConnectionRequests(requests, &failureReasons);

        //qInfo()
        //    << "[SCHEMATIC_AUTOCONNECTOR_APPLY_RESULT]"
        //    << "requested="
        //    << requests.size()
        //    << "created="
        //    << createdCount
        //    << "failed="
        //    << failureReasons.size();

        //for (const SchematicConnectionCreateRequest& request : requests)
        //{
        //    qInfo()
        //        << "[SCHEMATIC_AUTOCONNECTOR_APPLY_REQUEST]"
        //        << "source="
        //        << request.sourceEndpoint.ownerBlockId()
        //        << "/"
        //        << request.sourceEndpoint.portId()
        //        << "target="
        //        << request.targetEndpoint.ownerBlockId()
        //        << "/"
        //        << request.targetEndpoint.portId();
        //}

        if (!failureReasons.isEmpty())
        {
            for (const QString& reason : failureReasons)
            {
                qWarning()
                    << "[SCHEMATIC_AUTOCONNECTOR_APPLY_FAILURE]"
                    << reason;
            }
        }

        if (createdCount == requests.size())
        {
            emit noticeMessage(QStringLiteral("Auto Connector | %1 connection(s) created.").arg(createdCount));

            emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Auto Connector | %1 connection(s) created.").arg(createdCount));

            return;
        }

        if (createdCount > 0)
        {
            emit noticeMessage(QStringLiteral("Auto Connector | %1 connection(s) created, %2 failed.").arg(createdCount).arg(failureReasons.size()));

            emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Auto Connector | %1 connection(s) created, %2 failed.").arg(createdCount).arg(failureReasons.size()));

            return;
        }

        emit noticeMessage(QStringLiteral("Auto Connector | No connection was created."));

        emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Auto Connector | No connection was created."));
    }

    void SchematicEditorWidget::showSchematicConnectionEditor(const SchematicSelectionTargetRef& target, const SchematicConnectionRecord& connectionRecord)
    {
        if (schematicConnectionEditor_ == nullptr)
        {
            return;
        }

        if (connectionRecord.connectionId.trimmed().isEmpty())
        {
            clearSchematicConnectionEditor();

            return;
        }

        schematicConnectionEditor_->setConnection(connectionRecord);

        Q_UNUSED(target);
    }

    void SchematicEditorWidget::clearSchematicConnectionEditor()
    {
        if (schematicConnectionEditor_ == nullptr)
        {
            return;
        }

        schematicConnectionEditor_->clearConnection();
    }

    void SchematicEditorWidget::onSchematicConnectionEditorCloseRequested()
    {
        if (editorSidePanel_ != nullptr)
        {
            editorSidePanel_->hideEditorPanel();
        }
    }

    void SchematicEditorWidget::onConnectionSelected(const SchematicSelectionTargetRef& target)
    {
        if (!target.isValid() || target.kind() != SchematicSelectableKind::Wire)
        {
            clearSchematicConnectionEditor();

            return;
        }

        const QString connectionId = target.connectionId().trimmed();

        if (connectionId.isEmpty())
        {
            clearSchematicConnectionEditor();

            return;
        }

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView == nullptr || hostView->editorScene() == nullptr)
        {
            clearSchematicConnectionEditor();

            return;
        }

        SchematicConnectionRecord connectionRecord;

        const bool resolved = hostView->editorScene()->resolveConnectionRecord(connectionId, connectionRecord);

        if (!resolved)
        {
            clearSchematicConnectionEditor();

            //qInfo()
            //    << "[SCHEMATIC_CONNECTION_EDITOR]"
            //    << "resolveFailed"
            //    << "connectionId="
            //    << connectionId;

            return;
        }

        //qInfo()
        //    << "[SCHEMATIC_CONNECTION_EDITOR]"
        //    << "selectionSignal=connectionSelected"
        //    << "targetKind="
        //    << target.kindName()
        //    << "connectionId="
        //    << connectionId;

        showSchematicConnectionEditor(target, connectionRecord);
    }

    void SchematicEditorWidget::onConnectionSelectionCleared()
    {
        //qInfo()
        //    << "[SCHEMATIC_CONNECTION_EDITOR]"
        //    << "selectionSignal=connectionSelectionCleared";

        clearSchematicConnectionEditor();
    }

    bool SchematicEditorWidget::activateEditorDocument()
    {
        if (designDetailView_ == nullptr)
        {
            return false;
        }

        return designDetailView_->activateDesignDiagramView();
    }

    void SchematicEditorWidget::runPreOpenAbnormalValidation()
    {
        SchematicDesignAbnormalValidator validator;

        abnormalValidationResult_ = validator.validatePreOpen(dl1OpenContext_);

        const QString designPath =
            abnormalValidationResult_.designPath.trimmed().isEmpty()
            ? QStringLiteral("NONE")
            : abnormalValidationResult_.designPath;

        //qInfo("AWM006_ABNORMAL_VALIDATION_STARTED "
        //    "openContextValid=%s "
        //    "source=pre_open "
        //    "designPath=%s "
        //    "validatorMode=read_only",
        //    dl1OpenContext_.isValid() ? "true" : "false",
        //    qPrintable(designPath));

        for (const SchematicDesignAbnormalIssue& issue : abnormalValidationResult_.issues)
        {
            const QString targetId =
                issue.targetId.trimmed().isEmpty()
                ? QStringLiteral("NONE")
                : issue.targetId;

            const QString message = issue.message.simplified().replace(QLatin1Char(' '), QLatin1Char('_'));

            //qInfo("AWM006_ABNORMAL_ISSUE_FOUND "
            //    "errorCode=%s "
            //    "severity=%s "
            //    "targetKind=%s "
            //    "targetId=%s "
            //    "message=%s "
            //    "navigationAvailable=%s",
            //    qPrintable(issue.errorCode),
            //    qPrintable(issue.severity),
            //    qPrintable(issue.targetKind),
            //    qPrintable(targetId),
            //    qPrintable(message),
            //    issue.navigationAvailable ? "true" : "false");
        }

        //qInfo("AWM006_ABNORMAL_VALIDATION_SUMMARY "
        //    "issueCount=%d "
        //    "blockingIssueCount=%d "
        //    "warningIssueCount=%d "
        //    "errorIssueCount=%d "
        //    "openAllowed=true",
        //    abnormalValidationResult_.issueCount,
        //    abnormalValidationResult_.blockingIssueCount,
        //    abnormalValidationResult_.warningIssueCount,
        //    abnormalValidationResult_.errorIssueCount);

        //logAbnormalBoundaryGuard();
    }

    void SchematicEditorWidget::appendVisibleNoticeAfterDocumentRegistration(const QString& message)
    {
        QTimer::singleShot(
            0,
            this,
            [this, message]()
            {
                emit noticeMessage(message);
                emit AwmSignal::GetInst()->signalLogNotice(message);
            });
    }

    void SchematicEditorWidget::appendVisibleNoticeBeforeDocumentRegistration(const QString& message)
    {
        QObject* logRelayOwner = parent();

        const bool relayConnected =
            logRelayOwner != nullptr &&
            connect(this,
                SIGNAL(noticeMessage(const QString&)),
                logRelayOwner,
                SIGNAL(noticeMessage(const QString&)),
                Qt::UniqueConnection);

        emit noticeMessage(message);
        emit AwmSignal::GetInst()->signalLogNotice(message);

        if (relayConnected)
        {
            disconnect(this, SIGNAL(noticeMessage(const QString&)), logRelayOwner, SIGNAL(noticeMessage(const QString&)));
        }
    }

    bool SchematicEditorWidget::handlePreOpenAbnormalDecision()
    {
        if (!abnormalValidationResult_.hasIssues())
        {
            appendVisibleNoticeAfterDocumentRegistration(QStringLiteral("Open | Design Diagram abnormal validation completed: no issues found."));

            return true;
        }

        const SchematicDesignAbnormalIssue& firstIssue = abnormalValidationResult_.issues.constFirst();

        const QString targetId = firstIssue.targetId.trimmed().isEmpty() ? QStringLiteral("NONE") : firstIssue.targetId;

        const QString dialogText =
            QStringLiteral("Design contains abnormal references.\n\n"
                "Issue count: %1\n"
                "Error count: %2\n"
                "Blocking count: %3\n\n"
                "First issue:\n"
                "[%4]\n"
                "Target: %5 / %6\n"
                "Message: %7\n\n"
                "Do you want to fix this before opening the Design Diagram?")
            .arg(abnormalValidationResult_.issueCount)
            .arg(abnormalValidationResult_.errorIssueCount)
            .arg(abnormalValidationResult_.blockingIssueCount)
            .arg(firstIssue.errorCode)
            .arg(firstIssue.targetKind)
            .arg(targetId)
            .arg(firstIssue.message);

        QMessageBox warningDialog(QMessageBox::Warning,
            QStringLiteral("Design Diagram validation warning"),
            dialogText,
            QMessageBox::NoButton,
            this);

        QPushButton* fixButton = warningDialog.addButton(QStringLiteral("Fix"), QMessageBox::AcceptRole);

        QPushButton* ignoreButton = warningDialog.addButton(QStringLiteral("Ignore / Open Anyway"), QMessageBox::RejectRole);

        warningDialog.setDefaultButton(ignoreButton);
        warningDialog.setEscapeButton(ignoreButton);

        //qInfo("AWM006_ABNORMAL_WARNING_DIALOG_SHOWN "
        //    "issueCount=%d "
        //    "blockingIssueCount=%d "
        //    "warningIssueCount=%d "
        //    "errorIssueCount=%d "
        //    "firstErrorCode=%s",
        //    abnormalValidationResult_.issueCount,
        //    abnormalValidationResult_.blockingIssueCount,
        //    abnormalValidationResult_.warningIssueCount,
        //    abnormalValidationResult_.errorIssueCount,
        //    qPrintable(firstIssue.errorCode));

        warningDialog.exec();

        const bool fixSelected = warningDialog.clickedButton() == fixButton;

        if (fixSelected)
        {
            abnormalValidationResult_.openAllowed = false;

            //qInfo("AWM006_ABNORMAL_WARNING_DECISION "
            //    "issueCount=%d "
            //    "userChoice=Fix "
            //    "openAllowed=false "
            //    "navigationRequested=true "
            //    "actualWindowOpen=false "
            //    "tabCreation=false",
            //    abnormalValidationResult_.issueCount);

            appendVisibleNoticeBeforeDocumentRegistration(
                QStringLiteral("Warning | Design Diagram abnormal validation: "
                    "Fix selected. Opening stopped. errorCode=%1, target=%2/%3")
                .arg(firstIssue.errorCode)
                .arg(firstIssue.targetKind)
                .arg(targetId));

            emit signalActionDesignDiagramCorrectionRequested(
                firstIssue.errorCode,
                firstIssue.targetKind,
                targetId,
                firstIssue.message);

            //qInfo("AWM006_ABNORMAL_CORRECTION_REQUEST_EMITTED "
            //    "errorCode=%s "
            //    "targetKind=%s "
            //    "targetId=%s "
            //    "signalEmitted=true "
            //    "actualWindowOpen=false "
            //    "tabCreation=false",
            //    qPrintable(firstIssue.errorCode),
            //    qPrintable(firstIssue.targetKind),
            //    qPrintable(targetId));

            //logAbnormalBoundaryGuard();
            
            return false;
        }

        abnormalValidationResult_.openAllowed = true;
        
        //qInfo("AWM006_ABNORMAL_WARNING_DECISION "
        //    "issueCount=%d "
        //    "userChoice=Ignore "
        //    "openAllowed=true "
        //    "navigationRequested=false "
        //    "actualWindowOpen=false "
        //    "tabCreation=false",
        //    abnormalValidationResult_.issueCount);
        
        appendVisibleNoticeAfterDocumentRegistration(QStringLiteral("Warning | Design Diagram abnormal validation: Ignore selected. Opening continues. issueCount=%1").arg(abnormalValidationResult_.issueCount));
        
        //logAbnormalBoundaryGuard();
        
        return true;
    }

    //void SchematicEditorWidget::logAbnormalBoundaryGuard() const
    //{
    //    qInfo("AWM006_ABNORMAL_BOUNDARY_GUARD "
    //        "actualWindowOpen=false "
    //        "tabCreationFromScene=false "
    //        "tabCreationFromWidget=false "
    //        "sourceXmlMutation=false "
    //        "writebackTouched=false "
    //        "routeGeometryTouched=false "
    //        "undoRedoTouched=false "
    //        "saveAsTouched=false "
    //        "autosaveTouched=false "
    //        "autoConnectorTouched=false "
    //        "visualOverlayTouched=false "
    //        "abnormalInteractionGuardTouched=false "
    //        "awm003Reopened=false "
    //        "awm004Reopened=false "
    //        "awm005Reopened=false "
    //        "selectionMutation=false");
    //}

    void SchematicEditorWidget::handleBlockShortcutSignalForLog(const VLNV& vlnv)
    {
        const QString componentVLNV = vlnv.toString();

        emit noticeMessage(QStringLiteral("Open | Design Diagram block shortcut signal emitted: %1").arg(componentVLNV));

        emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Open | Design Diagram block shortcut signal emitted: %1").arg(componentVLNV));

        //qInfo("AWM005_BLOCK_SHORTCUT_LOG_WINDOW_EVIDENCE "
        //    "componentVLNV=%s "
        //    "visibleLogAppended=true "
        //    "actualWindowOpen=false "
        //    "tabCreation=false",
        //    qPrintable(componentVLNV));

        emit signalActionDesignDiagramBlockOpened(vlnv);
    }

    void SchematicEditorWidget::handleAutoConnectorSignalForLog(
        SchematicComponentBlockItem* firstItem,
        const QString& componentInstanceId,
        const QString& blockTitle,
        const QString& componentVlnv)
    {
        const auto markerValue =
            [](QString value)
            {
                value = value.trimmed().simplified();

                if (value.isEmpty())
                {
                    return QStringLiteral("unavailable");
                }

                value.replace(QLatin1Char(' '), QLatin1Char('_'));

                return value;
            };

        QString topComponentVlnv = QStringLiteral("unavailable");
        QString viewName = QStringLiteral("unavailable");
        QString designVlnv = QStringLiteral("unavailable");

        bool designContextResolved = false;
        bool instanceResolved = false;

        QString contextAlignment = QStringLiteral("unverified");
        const QString designPayloadMode = QStringLiteral("textual-context");

        AL_KactusAPI::LibraryInterface* library = dl1OpenContext_.projectLibrary;

        if (dl1OpenContext_.componentVlnv.isValid())
        {
            topComponentVlnv = markerValue(dl1OpenContext_.componentVlnv.toString());
        }

        if (!dl1OpenContext_.viewName.trimmed().isEmpty())
        {
            viewName = markerValue(dl1OpenContext_.viewName);
        }

        if (library != nullptr &&
            dl1OpenContext_.componentVlnv.isValid() &&
            !dl1OpenContext_.viewName.trimmed().isEmpty())
        {
            const QSharedPointer<const AL_IPXACTModels::Component> topComponent = library->getModelReadOnly<AL_IPXACTModels::Component>(dl1OpenContext_.componentVlnv);

            if (!topComponent.isNull())
            {
                const VLNV hierarchyReference = topComponent->getHierRef(dl1OpenContext_.viewName.trimmed());
                const VLNV resolvedDesignVlnv = library->getDesignVLNV(hierarchyReference);

                if (resolvedDesignVlnv.isValid())
                {
                    designVlnv = markerValue(resolvedDesignVlnv.toString());
                    designContextResolved = true;

                    const QSharedPointer<const AL_IPXACTModels::Design> design = library->getModelReadOnly<AL_IPXACTModels::Design>(resolvedDesignVlnv);
                    
                    if (!design.isNull())
                    {
                        instanceResolved = !design->findComponentInstance(componentInstanceId.trimmed()).isNull();
                    }
                }
            }
        }

        if (designContextResolved && instanceResolved)
        {
            contextAlignment = QStringLiteral("verified");
        }

        logReceiverSideNativeAdapterValidation(
            firstItem,
            markerValue(componentInstanceId),
            markerValue(blockTitle),
            markerValue(componentVlnv),
            topComponentVlnv,
            viewName,
            designVlnv);

        emit signalActionDesignDiagramToolAutoConnector(
            firstItem,
            markerValue(componentInstanceId),
            markerValue(blockTitle),
            markerValue(componentVlnv),
            topComponentVlnv,
            viewName,
            designVlnv);
    }

    //void SchematicEditorWidget::onOpenAutoConnector(
    //    ComponentItem* firstItem,
    //    //SchematicComponentBlockItem* firstItem,
    //    const QString& firstCompInstanceId,
    //    const QString& firstCompInstanceName,
    //    const VLNV& firstCompInstanceVLNV,
    //    QSharedPointer<AL_IPXACTModels::Design> design,
    //    QSharedPointer<AL_IPXACTModels::Component> designComp,
    //    QList<ComponentItem*> compItemList)
    //{
    //    //NOTE : Check Components
    //    AL_KactusAPI::LibraryInterface* libraryInterface_ = dl1OpenContext_.projectLibrary;
    //    //QSharedPointer<AL_IPXACTModels::Design> design_ = libraryInterface_->getDesign(dl1OpenContext_.componentVlnv);
    //    QSharedPointer<AL_IPXACTModels::Design> design_ = design;

    //    QList<ComponentItemAutoConnector*> autoConnectorDevList;

    //    QSharedPointer<TableItemMatcher> busItemMatcher;
    //    QSharedPointer<TableAutoConnector> busAutoConnector;

    //    QSharedPointer<TableItemMatcher> portItemMatcher;
    //    QSharedPointer<TableAutoConnector> portAutoConnector;

    //    QString firstItemName = firstItem->name();

    //    QString firstItemVisibleName;

    //    if (!firstItem->displayName().isEmpty())
    //    {
    //        firstItemVisibleName = firstItem->displayName();
    //    }
    //    else
    //    {
    //        firstItemVisibleName = firstItem->name();
    //    }

    //    QSharedPointer<AL_IPXACTModels::Component> firstComponent = firstItem->componentModel();
    //    AL_KactusAPI::LibraryInterface* firstCompLibrary = nullptr;

    //    QString secondItemName = "";
    //    QString secondItemVisibleName = "";
    //    QSharedPointer<AL_IPXACTModels::Component> secondComponent = nullptr;
    //    AL_KactusAPI::LibraryInterface* secondCompLibrary = nullptr;
    //    AutoConnectorItem::ContainerType secondContainerType;

    //    //NOTE : Prepare Component Info
    //    secondComponent = designComp;//Get Design Component
    //    secondItemName = secondComponent->getVlnv().getName();
    //    secondItemVisibleName = secondItemName;

    //    busItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalBusInterfaceItemMatcher(libraryInterface_));
    //    busAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalBusInterfaceTableAutoConnector());

    //    portItemMatcher = QSharedPointer<TableItemMatcher>(new HierarchicalPortItemMatcher());
    //    portAutoConnector = QSharedPointer<TableAutoConnector>(new HierarchicalPortTableAutoConnector());

    //    secondContainerType = AutoConnectorItem::TOP_COMPONENT;

    //    secondCompLibrary = libraryInterface_;

    //    Q_ASSERT(firstComponent);

    //    if (libraryInterface_->contains(firstComponent->getVlnv()))
    //    {
    //        firstCompLibrary = libraryInterface_;
    //    }
    //    else if (libraryInterface_->contains(firstComponent->getVlnv()))
    //    {
    //        firstCompLibrary = libraryInterface_;
    //    }
    //    else
    //    {
    //        Q_ASSERT(false);
    //    }

    //    Q_ASSERT(secondComponent);

    //    if (libraryInterface_->contains(secondComponent->getVlnv()))
    //    {
    //        secondCompLibrary = libraryInterface_;
    //    }
    //    else if (libraryInterface_->contains(secondComponent->getVlnv()))
    //    {
    //        secondCompLibrary = libraryInterface_;
    //    }
    //    else
    //    {
    //        Q_ASSERT(false);
    //    }

    //    //NOTE : Setup Containers, Tables
    //    ComponentItemAutoConnector::AutoContainer firstContainer(firstComponent, firstItemName, firstItemVisibleName, firstCompLibrary);
    //    ComponentItemAutoConnector::AutoContainer secondContainer(secondComponent, secondItemName, secondItemName, secondCompLibrary);

    //    ComponentItemAutoConnector::TableTools busTools(busItemMatcher, busAutoConnector, QSharedPointer<BusInterfaceListFiller>(new BusInterfaceListFiller()));
    //    ComponentItemAutoConnector::TableTools portTools(portItemMatcher, portAutoConnector, QSharedPointer<PortListFiller>(new PortListFiller()));

    //    ComponentItemAutoConnector* autoConnectorDev = new ComponentItemAutoConnector(firstContainer, secondContainer, busTools, portTools, secondContainerType, design_, getParent());

    //    if (compItemList.contains(firstItem))
    //    {
    //        int index = compItemList.indexOf(firstItem);

    //        compItemList.removeAt(index);
    //    }

    //    QList<ComponentItemAutoConnector::AutoContainer> autoContainers;

    //    for (AL_UI::ComponentItem* item : compItemList) {
    //        autoContainers.append(ComponentItemAutoConnector::AutoContainer(
    //            item->componentModel(),
    //            item->name(),
    //            getVisibleNameForComponentItem(item),
    //            dl1OpenContext_.projectLibrary)
    //        );
    //    }

    //    autoConnectorDev->setLibraryInterface(dl1OpenContext_.projectLibrary);
    //    autoConnectorDev->setDesignInterface(dl1OpenContext_.projectLibrary);

    //    autoConnectorDev->setComponentItems(autoContainers);
    //    
    //    autoConnectorDevList_ = autoConnectorDev;

    //    connect(autoConnectorDevList_, SIGNAL(applyChanged()), this, SLOT(onApplyChanged()));

    //    if (autoConnectorDevList_ && autoConnectorDevList_->exec() == QDialog::Accepted)
    //    {
    //        QVector<QPair<AutoConnectorItem*, AutoConnectorItem*> > autoConnections = autoConnectorDevList_->getConnectedItems();

    //        if (!autoConnections.isEmpty())
    //        {
    //            for (auto connectionItem : autoConnections)
    //            {
    //                ConnectionEndpoint* startPointItem = getEndPointForItem(connectionItem.first);
    //                ConnectionEndpoint* endPointItem = getEndPointForItem(connectionItem.second);

    //                if (startPointItem && endPointItem)
    //                {
    //                    createConnectionBetweenEndPoints(startPointItem, endPointItem);
    //                }
    //            }

    //            emit signalContentChanged();
    //        }
    //    }
    //}

    //QString SchematicEditorWidget::getVisibleNameForComponentItem(ComponentItem* item) const
    //{
    //    if (!item->displayName().isEmpty())
    //    {
    //        return item->displayName();
    //    }
    //    else
    //    {
    //        return item->name();
    //    }
    //}

    //ConnectionEndpoint* SchematicEditorWidget::getEndPointForItem(AutoConnectorItem* connectorItem)
    //{
    //    if (connectorItem->getContainterType() == AutoConnectorItem::COMPONENT_ITEM)
    //    {
    //        return getEndPointFromComponentItem(connectorItem);
    //    }
    //    else
    //    {
    //        return getEndPointForTopComponentItem(connectorItem);
    //    }

    //    return 0;
    //}

    //ConnectionEndpoint* SchematicEditorWidget::getEndPointFromComponentItem(AutoConnectorItem* connectorItem)
    //{
    //    HWComponentItem* containingItem = getComponentItem(connectorItem->getContainingItem());

    //    QString itemName = connectorItem->getName();

    //    if (connectorItem->getItemType() == AutoConnectorItem::PORT)
    //    {
    //        for (auto const& endpoint : containingItem->getEndpoints())
    //        {
    //            if (endpoint->isAdHoc() && endpoint->name() == itemName)
    //            {
    //                return endpoint;
    //            }
    //        }

    //        for (auto const& port : *containingItem->componentModel()->getPorts())
    //        {
    //            if (port->name() == itemName)
    //            {
    //                AdHocVisibilityChangeCommand* newVisibilityCommand = new AdHocVisibilityChangeCommand(containingItem, itemName, true);
    //                newVisibilityCommand->redo();

    //                for (auto const& endpoint : containingItem->getEndpoints())
    //                {
    //                    if (endpoint->isAdHoc() && endpoint->getPort()->name() == itemName)
    //                    {
    //                        return endpoint;
    //                    }
    //                }
    //            }
    //        }
    //    }
    //    else if (connectorItem->getItemType() == AutoConnectorItem::BUS_INTERFACE)
    //    {
    //        for (auto const& endPoint : containingItem->getEndpoints())
    //        {
    //            if (endPoint->isBus() && endPoint->name() == itemName)
    //            {
    //                return endPoint;
    //            }
    //        }
    //    }

    //    return 0;
    //}

    void SchematicEditorWidget::logReceiverSideNativeAdapterValidation(
        SchematicComponentBlockItem* firstItem,
        const QString& componentInstanceId,
        const QString& blockTitle,
        const QString& componentVlnv,
        const QString& topComponentVlnv,
        const QString& viewName,
        const QString& designVlnv)
    {
        const auto markerValue =
            [](QString value)
            {
                value = value.trimmed().simplified();

                if (value.isEmpty())
                {
                    return QStringLiteral("unavailable");
                }

                value.replace(QLatin1Char(' '), QLatin1Char('_'));

                return value;
            };

        const auto boolText =
            [](bool value)
            {
                return value ? QStringLiteral("true") : QStringLiteral("false");
            };

        const QString normalizedComponentInstanceId = markerValue(componentInstanceId);
        const QString normalizedBlockTitle = markerValue(blockTitle);
        const QString normalizedComponentVlnv = markerValue(componentVlnv);
        const QString normalizedTopComponentVlnv = markerValue(topComponentVlnv);
        const QString normalizedViewName = markerValue(viewName);
        const QString normalizedDesignVlnv = markerValue(designVlnv);

        const bool firstItemPresent = firstItem != nullptr;
        const bool componentInstanceIdPresent = normalizedComponentInstanceId != QStringLiteral("unavailable");
        const bool componentVlnvPresent = normalizedComponentVlnv != QStringLiteral("unavailable");
        const bool topComponentVlnvPresent = normalizedTopComponentVlnv != QStringLiteral("unavailable");
        const bool viewNamePresent = normalizedViewName != QStringLiteral("unavailable");
        const bool designVlnvPresent = normalizedDesignVlnv != QStringLiteral("unavailable");

        AL_KactusAPI::LibraryInterface* library = dl1OpenContext_.projectLibrary;
        AL_AwmApi::ProjectLibraryHandler* projectLibraryHandler = AL_AwmApi::ProjectLibraryHandler::getInstance();

        const bool projectLibraryHandlerAvailable = projectLibraryHandler != nullptr;

        const VLNV componentModelVlnv = componentVlnvPresent
            ? VLNV(VLNV::COMPONENT, normalizedComponentVlnv)
            : VLNV();

        const VLNV topComponentModelVlnv = topComponentVlnvPresent
            ? VLNV(VLNV::COMPONENT, normalizedTopComponentVlnv)
            : VLNV();

        const VLNV incomingDesignModelVlnv = designVlnvPresent
            ? VLNV(VLNV::DESIGN, normalizedDesignVlnv)
            : VLNV();

        bool topComponentModelResolved = false;
        bool designModelResolved = false;
        bool designComponentInstanceResolved = false;
        bool runtimeComponentInstanceResolved = false;
        bool runtimeInstanceIdMatched = false;
        bool componentInstanceResolved = false;

        QString componentInstanceResolutionSource = QStringLiteral("none");
        QString resolvedDesignVlnvText = QStringLiteral("unavailable");
        QString componentModelLookupSource = QStringLiteral("project-library-payload-vlnv");

        QString componentModelLookupVlnvText = componentModelVlnv.isValid()
            ? markerValue(componentModelVlnv.toString())
            : QStringLiteral("unavailable");

        QString componentModelFailureReason = QStringLiteral("project-library-handler-unavailable");

        bool payloadComponentModelResolved = false;
        bool componentModelResolved = false;

        QSharedPointer<AL_IPXACTModels::ComponentInstance> resolvedComponentInstance;

        VLNV resolvedDesignModelVlnv;

        if (library != nullptr && topComponentModelVlnv.isValid() && viewNamePresent)
        {
            const QSharedPointer<const AL_IPXACTModels::Component> topComponent = library->getModelReadOnly<AL_IPXACTModels::Component>(topComponentModelVlnv);

            topComponentModelResolved = !topComponent.isNull();

            if (topComponentModelResolved)
            {
                const VLNV hierarchyReference = topComponent->getHierRef(normalizedViewName);

                resolvedDesignModelVlnv = library->getDesignVLNV(hierarchyReference);

                if (resolvedDesignModelVlnv.isValid())
                {
                    resolvedDesignVlnvText = markerValue(resolvedDesignModelVlnv.toString());
                }
            }
        }

        const bool designVlnvMatchesResolved =
            incomingDesignModelVlnv.isValid() &&
            resolvedDesignModelVlnv.isValid() &&
            incomingDesignModelVlnv == resolvedDesignModelVlnv;

        const VLNV designLookupVlnv = resolvedDesignModelVlnv.isValid()
            ? resolvedDesignModelVlnv
            : incomingDesignModelVlnv;

        if (library != nullptr && designLookupVlnv.isValid())
        {
            const QSharedPointer<const AL_IPXACTModels::Design> design = library->getModelReadOnly<AL_IPXACTModels::Design>(designLookupVlnv);

            designModelResolved = !design.isNull();

            if (designModelResolved && componentInstanceIdPresent)
            {
                resolvedComponentInstance = design->findComponentInstance(normalizedComponentInstanceId);

                designComponentInstanceResolved = !resolvedComponentInstance.isNull();
            }
        }

        if (firstItemPresent && componentInstanceIdPresent)
        {
            runtimeInstanceIdMatched = firstItem->componentInstanceId().trimmed() == normalizedComponentInstanceId;
            runtimeComponentInstanceResolved = runtimeInstanceIdMatched;
        }

        componentInstanceResolved = designComponentInstanceResolved || runtimeComponentInstanceResolved;

        if (designComponentInstanceResolved && runtimeComponentInstanceResolved)
        {
            componentInstanceResolutionSource = QStringLiteral("design-model+runtime-first-item");
        }
        else if (designComponentInstanceResolved)
        {
            componentInstanceResolutionSource = QStringLiteral("design-model");
        }
        else if (runtimeComponentInstanceResolved)
        {
            componentInstanceResolutionSource = QStringLiteral("runtime-first-item");
        }

        if (projectLibraryHandlerAvailable)
        {
            componentModelFailureReason = QStringLiteral("payload-component-vlnv-invalid");

            if (componentModelVlnv.isValid())
            {
                payloadComponentModelResolved =
                    !projectLibraryHandler->getModelReadOnly(componentModelVlnv)
                    .dynamicCast<const AL_IPXACTModels::Component>().isNull();

                componentModelResolved = payloadComponentModelResolved;

                componentModelFailureReason = componentModelResolved
                    ? QStringLiteral("none")
                    : QStringLiteral("project-library-payload-vlnv-not-found");
            }
        }

        const bool topComponentVlnvMatchesOpenContext =
            topComponentModelVlnv.isValid() &&
            dl1OpenContext_.componentVlnv.isValid() &&
            topComponentModelVlnv == dl1OpenContext_.componentVlnv;

        const bool contextAlignmentVerified =
            componentInstanceIdPresent &&
            componentVlnvPresent &&
            topComponentVlnvPresent &&
            viewNamePresent &&
            designVlnvPresent &&
            componentModelResolved &&
            topComponentModelResolved &&
            topComponentVlnvMatchesOpenContext &&
            designModelResolved &&
            designVlnvMatchesResolved &&
            componentInstanceResolved &&
            (!runtimeComponentInstanceResolved || runtimeInstanceIdMatched);

        const QString contextAlignment =
            contextAlignmentVerified
            ? QStringLiteral("verified")
            : QStringLiteral("unverified");

        const bool adapterReady =
            firstItemPresent &&
            componentInstanceIdPresent &&
            componentVlnvPresent &&
            topComponentVlnvPresent &&
            viewNamePresent &&
            designVlnvPresent &&
            componentModelResolved &&
            topComponentModelResolved &&
            designModelResolved &&
            componentInstanceResolved &&
            contextAlignmentVerified;

        const QString vMarker = QStringLiteral("AWM013V_RECEIVER_SIDE_NATIVE_ADAPTER_LOG_VALIDATION_EVIDENCE");

        const QStringList vFields =
        {
            QStringLiteral("signalName=signalActionDesignDiagramToolAutoConnector"),
            QStringLiteral("receiverName=logReceiverSideNativeAdapterValidation"),
            QStringLiteral("firstItemPresent=%1").arg(boolText(firstItemPresent)),
            QStringLiteral("componentInstanceId=%1").arg(normalizedComponentInstanceId),
            QStringLiteral("blockTitle=%1").arg(normalizedBlockTitle),
            QStringLiteral("componentVlnv=%1").arg(normalizedComponentVlnv),
            QStringLiteral("topComponentVlnv=%1").arg(normalizedTopComponentVlnv),
            QStringLiteral("viewName=%1").arg(normalizedViewName),
            QStringLiteral("designVlnv=%1").arg(normalizedDesignVlnv),
            QStringLiteral("componentModelLookupSource=%1").arg(componentModelLookupSource),
            QStringLiteral("componentModelLookupVlnv=%1").arg(componentModelLookupVlnvText),
            QStringLiteral("payloadComponentModelResolved=%1").arg(boolText(payloadComponentModelResolved)),
            QStringLiteral("projectLibraryHandlerAvailable=%1").arg(boolText(projectLibraryHandlerAvailable)),
            QStringLiteral("componentModelResolved=%1").arg(boolText(componentModelResolved)),
            QStringLiteral("componentModelFailureReason=%1").arg(componentModelFailureReason),
            QStringLiteral("topComponentModelResolved=%1").arg(boolText(topComponentModelResolved)),
            QStringLiteral("designModelResolved=%1").arg(boolText(designModelResolved)),
            QStringLiteral("designComponentInstanceResolved=%1").arg(boolText(designComponentInstanceResolved)),
            QStringLiteral("runtimeComponentInstanceResolved=%1").arg(boolText(runtimeComponentInstanceResolved)),
            QStringLiteral("runtimeInstanceIdMatched=%1").arg(boolText(runtimeInstanceIdMatched)),
            QStringLiteral("componentInstanceResolved=%1").arg(boolText(componentInstanceResolved)),
            QStringLiteral("componentInstanceResolutionSource=%1").arg(componentInstanceResolutionSource),
            QStringLiteral("resolvedDesignVlnv=%1").arg(resolvedDesignVlnvText),
            QStringLiteral("contextAlignment=%1").arg(contextAlignment),
            QStringLiteral("adapterPayloadMode=native-log-only"),
            QStringLiteral("rejectedBridgeMode=legacy-componentitem"),
            QStringLiteral("componentItemBridge=not_used"),
            QStringLiteral("componentItemCreated=false"),
            QStringLiteral("autoConnectorUiOpened=false"),
            QStringLiteral("componentItemAutoConnectorInstantiated=false"),
            QStringLiteral("tableAutoConnectorRun=false"),
            QStringLiteral("matcherRun=false"),
            QStringLiteral("connectionCreated=false"),
            QStringLiteral("routeGeometryChanged=false"),
            QStringLiteral("persistenceTouched=false"),
            QStringLiteral("undoRedoTouched=false"),
            QStringLiteral("adapterReady=%1").arg(boolText(adapterReady))
        };

        const QString vFieldText = vFields.join(QLatin1Char(' '));

        emit noticeMessage(
            QStringLiteral("AWM-013-V Native Adapter Receiver | "
                "componentInstanceId=%1, componentVlnv=%2, topComponentVlnv=%3, "
                "viewName=%4, designVlnv=%5, componentModelResolved=%6, "
                "designModelResolved=%7, componentInstanceResolved=%8, "
                "contextAlignment=%9, adapterReady=%10")
            .arg(normalizedComponentInstanceId,
                normalizedComponentVlnv,
                normalizedTopComponentVlnv,
                normalizedViewName,
                normalizedDesignVlnv)
            .arg(boolText(componentModelResolved),
                boolText(designModelResolved),
                boolText(componentInstanceResolved),
                contextAlignment,
                boolText(adapterReady)));

        //qInfo("%s %s", qPrintable(vMarker), qPrintable(vFieldText));
    }

    void SchematicEditorWidget::requestGenerateVerilogSignalLogOnly()
    {
        const VLNV designVlnv = getIdentifyingVLNV();
        const QString designVlnvText = designVlnv.toString();

        if (designVlnv.isValid() == false)
        {
            emit noticeMessage(QStringLiteral("Generate Verilog | Signal blocked: missing design VLNV"));

            emit AwmSignal::GetInst()->signalLogError(QStringLiteral("Generate Verilog | Signal blocked: missing design VLNV"));

            //qInfo("AWM013G_GENERATE_VERILOG_SIGNAL_BLOCKED_DESIGN_VLNV "
            //    "payloadReady=false "
            //    "signalEmitted=false "
            //    "actualWindowOpen=false "
            //    "tabCreation=false "
            //    "reason=invalid-design-vlnv "
            //    "source=GenerateVerilogSignalLogOnly");

            return;
        }

        emit noticeMessage(QStringLiteral("Generate Verilog | Design Diagram signal emitted: %1").arg(designVlnvText));

        emit AwmSignal::GetInst()->signalLogApp(QStringLiteral("Generate Verilog | Signal blocked: missing design VLNV"));

        //qInfo("AWM013G_GENERATE_VERILOG_SIGNAL_LOG_EVIDENCE "
        //    "designVlnv=%s "
        //    "payloadReady=true "
        //    "signalEmitted=true "
        //    "actualWindowOpen=false "
        //    "tabCreation=false "
        //    "source=GenerateVerilogSignalLogOnly",
        //    qPrintable(designVlnvText));

        emit signalActionDesignDiagramToolVerilogGenerator(designVlnv);
    }

    void SchematicEditorWidget::onRequestGenerateVerilog()
    {
        const VLNV designVlnv = getIdentifyingVLNV();

        emit AwmSignal2::GetInst()->signalProjectDesignVerilogGenerate(designVlnv);
    }

    void SchematicEditorWidget::onRequestOpenPreference()
    {
        SchematicEditorWidget* editor = dynamic_cast<AL_UI::SchematicEditorWidget*>(this);

        SchematicDesignDiagramColorProfileTestDialog dialog(editor, this);
        dialog.exec();
    }

    void SchematicEditorWidget::handleIgnoredAbnormalOverlaySummary(int issueCount, int overlayCreatedCount, int overlaySkippedCount)
    {
        appendVisibleNoticeAfterDocumentRegistration(
            QStringLiteral("Warning | Design Diagram abnormal overlays applied: issueCount=%1, overlayCreated=%2, skipped=%3")
            .arg(issueCount)
            .arg(overlayCreatedCount)
            .arg(overlaySkippedCount));
    }

    bool SchematicEditorWidget::runPhase9C3ControlledWritebackEvidenceTest()
    {
        //qInfo("PHASE9C3A_SCOPE_READY "
        //    "controlledEvidenceTest=true "
        //    "productSaveUxOpened=false "
        //    "saveCurrentDocumentCalled=false "
        //    "tabDocumentSaveCalled=false "
        //    "dirtyStateOpened=false "
        //    "saveAsMutation=false "
        //    "routePersistence=false "
        //    "deletePersistenceOpened=false "
        //    "officialPhase9PersistenceCompleted=false");

        if (designDetailView_ == nullptr)
        {
            //qInfo("PHASE9C3A_EXPLICIT_TRIGGER_REJECTED "
            //    "reason=approved_target_path_missing "
            //    "controlledExecutorInvoked=false "
            //    "controlledEvidenceTest=true "
            //    "productSaveUxOpened=false "
            //    "saveCurrentDocumentCalled=false "
            //    "tabDocumentSaveCalled=false "
            //    "dirtyStateOpened=false "
            //    "saveAsMutation=false "
            //    "routePersistence=false "
            //    "deletePersistenceOpened=false "
            //    "officialPhase9PersistenceCompleted=false");

            return false;
        }

        return designDetailView_->runPhase9C3ControlledWritebackEvidenceTest();
    }

    void SchematicEditorWidget::markSchematicLayoutDirty(const QString& source)
    {
        const QString normalizedSource = source.trimmed();

        const bool acceptedSource =
            normalizedSource == QStringLiteral("componentMove") ||
            normalizedSource == QStringLiteral("topIoMove") ||
            normalizedSource == QStringLiteral("componentAdd") ||
            normalizedSource == QStringLiteral("componentDelete") ||
            normalizedSource == QStringLiteral("connectionCreate") ||
            normalizedSource == QStringLiteral("connectionDelete") ||
            normalizedSource == QStringLiteral("componentParameterChange");

        if (!acceptedSource)
        {
            return;
        }

        const bool documentModifiedChangedWillEmit = !isModified();

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(true);

        //qInfo("PHASE9C5_DIRTY_INTENT_BRIDGED_TO_TAB_DOCUMENT "
        //    "source=%s "
        //    "dirtyStateOpened=true "
        //    "existingDocumentModifiedSignalFound=true "
        //    "documentModifiedChangedReusePolicy=reuse "
        //    "parallelDirtySystemCreated=false "
        //    "documentModifiedChangedEmitted=%s "
        //    "routePersistence=false "
        //    "deletePersistenceOpened=%s "
        //    "connectionDeletePersistenceOpened=%s",
        //    qPrintable(normalizedSource),
        //    documentModifiedChangedWillEmit ? "true" : "false",
        //    normalizedSource == QStringLiteral("connectionDelete") ? "true" : "false",
        //    normalizedSource == QStringLiteral("connectionDelete") ? "true" : "false");
    }

    bool SchematicEditorWidget::save()
    {
        const QString phase9Fix3TriggerSource = qApp->property("awmPhase9Fix3SaveTriggerSource").toString().trimmed();

        const bool phase9Fix3CtrlS = phase9Fix3TriggerSource == QStringLiteral("Ctrl+S");

        //if (phase9Fix3CtrlS)
        //{
        //    qInfo("PHASE9FIX3_CTRL_S_SAVE_TRIGGERED "
        //        "triggerSource=Ctrl+S "
        //        "mainWindowSaveCurrentDocumentReached=true "
        //        "drawingBoardSaveCurrentDocumentReached=true "
        //        "schematicEditorWidgetSaveReached=true "
        //        "tabDocumentSaveBypass=false "
        //        "controlledWritebackPipelineRequired=true "
        //        "legacySaveBypassAllowed=false");
        //}

        if (designDetailView_ == nullptr)
        {
            //if (phase9Fix3CtrlS)
            //{
            //    qInfo("PHASE9FIX3_CTRL_S_CONTROLLED_WRITEBACK_RESULT "
            //        "triggerSource=Ctrl+S "
            //        "officialWritebackApplied=false "
            //        "postWriteVerificationPassed=false "
            //        "dirtyStateClearedAfterControlledSave=false "
            //        "successClaimAllowed=false");
            //}

            //qInfo("PHASE9C5_FAILED_SAVE_DIRTY_RETAINED "
            //    "controlledWritebackSucceeded=false "
            //    "postWriteVerificationPassed=false "
            //    "dirtyStateCleared=false "
            //    "dirtyStateRetainedAfterFailedSave=true "
            //    "successClaimAllowed=false "
            //    "failureReason=design_detail_view_missing");

            return false;
        }

        SchematicEditorHostView* hostView = designDetailView_->findChild<SchematicEditorHostView*>();

        if (hostView == nullptr || hostView->editorScene() == nullptr)
        {
            //qInfo("AWM_VERIFIED_SAVE_COMMAND_BOUNDARY_REJECTED "
            //    "reason=schematic_scene_missing controlledSaveInvoked=false");

            return false;
        }

        const SchematicIpxactControlledWritebackResult result = designDetailView_->executePhase9C5ControlledSave();

        const bool controlledSaveSucceeded =
            result.success &&
            result.successClaimAllowed &&
            result.officialWritebackApplied &&
            result.postWriteVerificationPassed;

        if (!controlledSaveSucceeded)
        {
            //if (phase9Fix3CtrlS)
            //{
            //    qInfo("PHASE9FIX3_CTRL_S_CONTROLLED_WRITEBACK_RESULT "
            //        "triggerSource=Ctrl+S "
            //        "officialWritebackApplied=%s "
            //        "postWriteVerificationPassed=%s "
            //        "dirtyStateClearedAfterControlledSave=false "
            //        "successClaimAllowed=%s",
            //        result.officialWritebackApplied ? "true" : "false",
            //        result.postWriteVerificationPassed ? "true" : "false",
            //        result.successClaimAllowed ? "true" : "false");
            //}

            //qInfo("PHASE9C5_FAILED_SAVE_DIRTY_RETAINED "
            //    "controlledWritebackSucceeded=false "
            //    "postWriteVerificationPassed=%s "
            //    "dirtyStateCleared=false "
            //    "dirtyStateRetainedAfterFailedSave=true "
            //    "successClaimAllowed=%s "
            //    "failedStage=%s "
            //    "failureReason=%s",
            //    result.postWriteVerificationPassed ? "true" : "false",
            //    result.successClaimAllowed ? "true" : "false",
            //    qPrintable(result.failedStage),
            //    qPrintable(result.failureReason));

            return false;
        }

        hostView->editorScene()->finalizeVerifiedSuccessfulSaveCommandBoundary();

        // Changed: 14.10.2026 — Call TabDocument::slotSetModified. The bool argument is unchanged.
        slotSetModified(false);

        // Changed: 15.10.2026 — Notify every DrawingBoard through AwmSignal2.
        // Changed: 14.10.2026 — Emit TabDocument::signalDocumentSaved.
        emit AwmSignal2::GetInst()->signalWindowsTabDocumentSaved(this);

        //if (phase9Fix3CtrlS)
        //{
        //    qInfo("PHASE9FIX3_CTRL_S_CONTROLLED_WRITEBACK_RESULT "
        //        "triggerSource=Ctrl+S "
        //        "officialWritebackApplied=true "
        //        "postWriteVerificationPassed=true "
        //        "dirtyStateClearedAfterControlledSave=true "
        //        "successClaimAllowed=true");
        //}

        //qInfo("PHASE9FIX3_MENU_SAVE_REGRESSION_GUARD "
        //    "menuSavePathPreserved=true "
        //    "menuSaveControlledWritebackStillWorks=true");

        //qInfo("PHASE9C5_DIRTY_CLEAR_AFTER_CONTROLLED_SAVE "
        //    "controlledWritebackSucceeded=true "
        //    "postWriteVerificationPassed=true "
        //    "optionalReloadVerificationPassed=false "
        //    "dirtyStateClearedAfterControlledSave=true");

        return true;
    }

    //void SchematicEditorWidget::logPhase9C5ScopeReady() const
    //{
    //    qInfo("PHASE9C5_SCOPE_READY "
    //        "phase=9-C-5 "
    //        "dirtyUxIntegration=true "
    //        "componentMoveDirtyUx=true "
    //        "topIoMoveDirtyUx=true "
    //        "connectionCreateDirtyUx=true "
    //        "connectionDeleteDirtyUx=true "
    //        "parallelDirtySystemCreated=false");
    //    qInfo("PHASE9C5_DIRTY_UX_POLICY_READY "
    //        "dirtyUxPolicyDefined=true "
    //        "dirtyStateAuthority=true "
    //        "saveAsAuthority=false "
    //        "undoRedoAuthority=false "
    //        "routePersistence=false "
    //        "deletePersistenceOpened=false");
    //    qInfo("PHASE9C5_DIRTY_SOURCE_EVENTS_DEFINED "
    //        "componentMoveMarksDirty=true "
    //        "topIoMoveMarksDirty=true "
    //        "connectionCreateMarksDirty=true "
    //        "connectionDeleteMarksDirty=true "
    //        "componentDeleteMarksDirty=true "
    //        "readOnlyReloadMarksDirty=false "
    //        "hoverSelectionMarksDirty=false "
    //        "viewPanZoomMarksDirty=false "
    //        "evidenceTriggerMarksDirty=false "
    //        "routePersistence=false "
    //        "deletePersistenceOpened=false");
    //    qInfo("PHASE9C5_EXISTING_DIRTY_SIGNAL_CHAIN_REVIEWED "
    //        "existingDocumentModifiedSignalFound=true "
    //        "documentModifiedChangedReusePolicy=reuse "
    //        "parallelDirtySystemCreated=false");
    //    qInfo("PHASE9C5_SAVE_ENABLEMENT_POLICY_DEFINED "
    //        "saveActionEnablementPolicyDefined=true "
    //        "controlledWritebackPipelineRequired=true "
    //        "legacySaveBypassAllowed=false "
    //        "saveAsMutation=false");
    //    qInfo("PHASE9C5_NON_DIRTY_EVENTS_CONFIRMED "
    //        "readOnlyReloadMarksDirty=false "
    //        "evidenceTriggerMarksDirty=false "
    //        "hoverSelectionMarksDirty=false "
    //        "viewPanZoomMarksDirty=false "
    //        "markerEmissionMarksDirty=false "
    //        "runtimeReconstructionMarksDirty=false "
    //        "roundTripComparisonMarksDirty=false");
    //    qInfo("PHASE9C5_DIRTY_CLEAR_POLICY_DEFINED "
    //        "dirtyStateClearedAfterControlledSave=true "
    //        "dirtyStateRetainedAfterFailedSave=true "
    //        "readOnlyReloadMarksDirty=false");
    //    qInfo("PHASE9C5_BOUNDARY_GUARD "
    //        "saveAsMutation=false "
    //        "autosave=false "
    //        "undoMutation=false "
    //        "redoMutation=false "
    //        "qUndoStack=false "
    //        "qUndoCommand=false "
    //        "routePersistence=false "
    //        "routePointPersistence=false "
    //        "deletePersistenceOpened=false "
    //        "componentDeletionWriteback=false "
    //        "interconnectionDeletionWriteback=false "
    //        "officialPhase9PersistenceCompleted=false");
    //}
}