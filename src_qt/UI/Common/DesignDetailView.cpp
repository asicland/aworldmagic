#include <UI/BuildOptions.h>

#include "DesignDetailView.h"

#include "UI/SchematicEditor/SchematicEditorHostView.h"
#include "UI/SchematicEditor/SchematicEditorScene.h"



namespace AL_UI
{
    DesignDetailView::DesignDetailView(QWidget* parent)
        : QWidget(parent)
        , diagramContainer_(nullptr)
        , diagramContainerLayout_(nullptr)
        , hostView_(nullptr)
        , dl1OpenContext_()
        , pendingIgnoredAbnormalIssues_()
        , colorProfile_(SchematicDesignDiagramColorProfile::defaultProfile())
    {
        QVBoxLayout* rootLayout = new QVBoxLayout(this);
        rootLayout->setContentsMargins(0, 0, 0, 0);
        rootLayout->setSpacing(0);
        setLayout(rootLayout);
    }

    void DesignDetailView::setIgnoredAbnormalIssues(
        const QVector<SchematicDesignAbnormalIssue>& issues)
    {
        pendingIgnoredAbnormalIssues_ = issues;
        if (hostView_ != nullptr && hostView_->editorScene() != nullptr)
        {
            hostView_->editorScene()->setIgnoredAbnormalIssues(pendingIgnoredAbnormalIssues_);
        }
    }

    void DesignDetailView::setDl1OpenContext(const SchematicDl1OpenContext& context)
    {
        dl1OpenContext_ = context;
        if (hostView_ != nullptr)
        {
            hostView_->setDl1OpenContext(dl1OpenContext_);
            hostView_->setDesignDiagramColorProfile(colorProfile_);
        }
    }

    void DesignDetailView::setDesignDiagramColorProfile(
        const SchematicDesignDiagramColorProfile& profile)
    {
        colorProfile_ = profile;
        if (hostView_ != nullptr)
        {
            hostView_->setDesignDiagramColorProfile(colorProfile_);
        }
    }

    bool DesignDetailView::initializeDesignDiagramView()
    {
        if (!ensureDiagramContainer())
        {
            return false;
        }

        if (!ensureSchematicEditorEmbedded())
        {
            return false;
        }

        return true;
    }

    bool DesignDetailView::activateDesignDiagramView()
    {
        if (hostView_ == nullptr)
        {
            return false;
        }

        hostView_->show();
        hostView_->raise();
        hostView_->setFocus();

        return true;
    }

    bool DesignDetailView::runPhase9C3ControlledWritebackEvidenceTest()
    {
        SchematicEditorScene* scene = hostView_ != nullptr ? hostView_->editorScene() : nullptr;
        const QString approvedTargetPath =
            scene != nullptr ? scene->phase9C3AApprovedDesignXmlPath().trimmed() : QString();

        if (scene == nullptr || approvedTargetPath.isEmpty())
        {
            qInfo("PHASE9C3A_EXPLICIT_TRIGGER_REJECTED "
                "reason=approved_target_path_missing "
                "controlledExecutorInvoked=false "
                "controlledEvidenceTest=true "
                "productSaveUxOpened=false "
                "saveCurrentDocumentCalled=false "
                "tabDocumentSaveCalled=false "
                "dirtyStateOpened=false "
                "saveAsMutation=false "
                "routePersistence=false "
                "deletePersistenceOpened=false "
                "officialPhase9PersistenceCompleted=false");
            return false;
        }

        qInfo("PHASE9C3A_EXPLICIT_EVIDENCE_TRIGGER_READY "
            "triggerSource=menuAction "
            "triggerLabel=Phase9C3ControlledWritebackEvidenceTest "
            "controlledEvidenceTest=true "
            "productSaveUxOpened=false "
            "saveCurrentDocumentCalled=false "
            "tabDocumentSaveCalled=false "
            "dirtyStateOpened=false "
            "saveAsMutation=false "
            "routePersistence=false "
            "deletePersistenceOpened=false "
            "officialPhase9PersistenceCompleted=false");
        qInfo("PHASE9C3A_CONTROLLED_EXECUTOR_INVOCATION_REQUESTED "
            "inputSource=currentSchematicEditorWidget "
            "approvedTargetSource=resolvedDesignXmlPath "
            "approvedTargetPath=%s "
            "controlledExecutorInvoked=true "
            "controlledEvidenceTest=true "
            "productSaveUxOpened=false "
            "saveCurrentDocumentCalled=false "
            "tabDocumentSaveCalled=false "
            "dirtyStateOpened=false "
            "saveAsMutation=false "
            "routePersistence=false "
            "deletePersistenceOpened=false "
            "officialPhase9PersistenceCompleted=false",
            qPrintable(approvedTargetPath));

        scene->executePhase9C3ControlledWritebackForApprovedTarget(approvedTargetPath);
        return true;
    }

    SchematicIpxactControlledWritebackResult DesignDetailView::executePhase9C5ControlledSave()
    {
        SchematicIpxactControlledWritebackResult result;
        SchematicEditorScene* scene = hostView_ != nullptr ? hostView_->editorScene() : nullptr;
        const QString approvedTargetPath =
            scene != nullptr ? scene->phase9C3AApprovedDesignXmlPath().trimmed() : QString();

        if (scene == nullptr || approvedTargetPath.isEmpty())
        {
            result.failedStage = QStringLiteral("phase9c5_save_target_resolution");
            result.failureReason = QStringLiteral("approved_target_path_missing");
            return result;
        }

        return scene->executePhase9C3ControlledWritebackForApprovedTarget(approvedTargetPath);
    }

    bool DesignDetailView::ensureDiagramContainer()
    {
        if (diagramContainer_ != nullptr && diagramContainerLayout_ != nullptr)
        {
            return true;
        }

        diagramContainer_ = new QWidget(this);
        diagramContainerLayout_ = new QVBoxLayout(diagramContainer_);
        diagramContainerLayout_->setContentsMargins(0, 0, 0, 0);
        diagramContainerLayout_->setSpacing(0);

        layout()->addWidget(diagramContainer_);

        return true;
    }

    bool DesignDetailView::ensureSchematicEditorEmbedded()
    {
        if (diagramContainerLayout_ == nullptr)
        {
            return false;
        }

        if (hostView_ != nullptr)
        {
            return true;
        }

        hostView_ = new SchematicEditorHostView(diagramContainer_);
        hostView_->setDl1OpenContext(dl1OpenContext_);
        hostView_->setDesignDiagramColorProfile(colorProfile_);
        if (hostView_->editorScene() != nullptr)
        {
            connect(hostView_->editorScene(), SIGNAL(schematicLayoutDirtyIntent(QString)),
                this, SIGNAL(schematicLayoutDirtyIntent(QString)), Qt::UniqueConnection);
            connect(hostView_->editorScene(),
                SIGNAL(signalActionDesignDiagramBlockOpened(const VLNV&)),
                this,
                SIGNAL(signalActionDesignDiagramBlockOpened(const VLNV&)),
                Qt::UniqueConnection);
            connect(hostView_->editorScene(),
                SIGNAL(ignoredAbnormalOverlaySummary(int, int, int)),
                this,
                SIGNAL(ignoredAbnormalOverlaySummary(int, int, int)),
                Qt::UniqueConnection);
            if (!pendingIgnoredAbnormalIssues_.isEmpty())
            {
                hostView_->editorScene()->setIgnoredAbnormalIssues(
                    pendingIgnoredAbnormalIssues_);
            }
        }
        diagramContainerLayout_->addWidget(hostView_);

        // 좌측
    //    hostView_->setToolStripArea(SchematicEditorHostView::ToolStripLeft);

        // 우측
    //    hostView_->setToolStripArea(SchematicEditorHostView::ToolStripRight);

        // 상단
    //    hostView_->setToolStripArea(SchematicEditorHostView::ToolStripTop);

        // 하단
    //    hostView_->setToolStripArea(SchematicEditorHostView::ToolStripBottom);

        return true;
    }
}
