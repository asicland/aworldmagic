#pragma once



#include <UI/BuildOptionsH.h>

#include "UI/SchematicEditor/SchematicDesignAbnormalIssue.h"
#include "UI/SchematicEditor/SchematicDesignDiagramColorProfile.h"
#include "UI/SchematicEditor/SchematicDl1OpenContext.h"
#include "UI/SchematicEditor/SchematicIpxactControlledWritebackExecutor.h"



namespace AL_UI
{
    class SchematicEditorHostView;

    class DesignDetailView : public QWidget
    {
        Q_OBJECT

    public:
        explicit DesignDetailView(QWidget* parent = nullptr);

        void setDl1OpenContext(const SchematicDl1OpenContext& context);
        void setIgnoredAbnormalIssues(const QVector<SchematicDesignAbnormalIssue>& issues);
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);
        bool initializeDesignDiagramView();
        bool activateDesignDiagramView();
        bool runPhase9C3ControlledWritebackEvidenceTest();
        SchematicIpxactControlledWritebackResult executePhase9C5ControlledSave();

    signals:
        void schematicLayoutDirtyIntent(QString source);
        void signalActionDesignDiagramBlockOpened(const VLNV& vlnv);
        void ignoredAbnormalOverlaySummary(int issueCount,
            int overlayCreatedCount,
            int overlaySkippedCount);

    private:
        bool ensureDiagramContainer();
        bool ensureSchematicEditorEmbedded();

    private:
        QWidget* diagramContainer_;
        QVBoxLayout* diagramContainerLayout_;
        SchematicEditorHostView* hostView_;
        SchematicDl1OpenContext dl1OpenContext_;
        QVector<SchematicDesignAbnormalIssue> pendingIgnoredAbnormalIssues_;
        SchematicDesignDiagramColorProfile colorProfile_;
    };
}



