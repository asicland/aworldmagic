#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/DesignDiagram.h>

#include <UI/SchematicEditor/SchematicConnectionCreateRequest.h>
#include <UI/SchematicEditor/SchematicDesignAbnormalIssue.h>
#include <UI/SchematicEditor/SchematicDesignDiagramColorProfile.h>
#include <UI/SchematicEditor/SchematicDl1OpenContext.h>

#include <UI/SchematicEditor/SchematicAutoConnector/SchematicAutoConnector.h>
#include <UI/SchematicEditor/SchematicAutoConnector/SchematicAutoConnectorContext.h>

#include <UI/SchematicEditor/SchematicComponentInstanceEditor/SchematicComponentInstanceEditor.h>

#include <UI/SchematicEditor/SchematicConnectionEditor/SchematicConnectionEditor.h>

#include <UI/Widgets/TabDocument/TabDocument.h>



namespace AL_UI
{
    class AutoConnectorItem;
    class ComponentItem;
    class ComponentItemAutoConnector;
    class DesignDiagram;
    class DesignDetailView;
    class HWComponentItem;
    class SchematicComponentBlockItem;
    class SchematicAutoConnector;
    struct SchematicAutoConnectorContext;
    class SchematicEditorHostView;
    class SchematicEditorSidePanel;
    class SchematicSelectionTargetRef;

    class AL_UI_EXPORT SchematicEditorWidget : public AL_UI::TabDocument
    {
        Q_OBJECT

    public:
        explicit SchematicEditorWidget(QWidget* parent = nullptr);
        virtual ~SchematicEditorWidget();

        virtual VLNV getIdentifyingVLNV() const override;

        /*!
         * Absolute path of the component XML that opened this schematic.
         * Added: 19.10.2026
         *
         * @return Project-library path of the identifying VLNV, or empty.
         */
        QString DocumentXmlPath() const override;

        void setDl1OpenContext(const SchematicDl1OpenContext& context);
        bool initializeEditorDocument();
        bool activateEditorDocument();
        bool runPhase9C3ControlledWritebackEvidenceTest();

        void setColorDesignDiagramEditorBG(QColor color);
        void setColorDesignDiagramToolBoxBG(QColor color);

        void setColorDesignDiagramBlockBG(QColor color);
        void setColorDesignDiagramIoMasterBG(QColor color);
        void setColorDesignDiagramIoSlaveBG(QColor color);
        void setColorDesignDiagramIoSystemBG(QColor color);

        void setColorDesignDiagramBlockOL(QColor color);
        void setColorDesignDiagramIoOL(QColor color);
        void setColorDesignDiagramWireOL(QColor color);

        void setColorDesignDiagramBlockLabel(QColor color);
        void setColorDesignDiagramIoLabel(QColor color);

        void setColorDesignDiagramBlockHighOL(QColor color);
        void setColorDesignDiagramIoHighOL(QColor color);
        void setColorDesignDiagramWireHighOL(QColor color);
        void setColorDesignDiagramWireClockHighOL(QColor color);
        void setColorDesignDiagramWireResetHighOL(QColor color);

        void setColorDesignDiagramErrorBlockBG(QColor color);
        void setColorDesignDiagramErrorIoBG(QColor color);
        void setColorDesignDiagramErrorWireOL(QColor color);

        const SchematicDesignDiagramColorProfile& designDiagramColorProfile() const;
        void setDesignDiagramColorProfile(const SchematicDesignDiagramColorProfile& profile);

    public slots:
        void markSchematicLayoutDirty(const QString& source);
        void requestGenerateVerilogSignalLogOnly();
        //void onOpenAutoConnector(ComponentItem* firstItem, QList<ComponentItem*> componentItems);
        //void onOpenAutoConnector(
        //    ComponentItem* firstItem,
        //    //SchematicComponentBlockItem* firstItem,
        //    const QString& firstCompInstanceId,
        //    const QString& firstCompInstanceName,
        //    const VLNV& firstCompInstanceVLNV,
        //    QSharedPointer <AL_IPXACTModels::Design> design,
        //    QSharedPointer < AL_IPXACTModels::Component> designComp,
        //    QList<ComponentItem*> compItemList);
        void onRequestGenerateVerilog();
        void onRequestOpenPreference();

    private slots:
        void handleBlockShortcutSignalForLog(const VLNV& vlnv);
        void handleAutoConnectorSignalForLog(
            SchematicComponentBlockItem* firstItem,
            const QString& componentInstanceId,
            const QString& blockTitle,
            const QString& componentVlnv);
        void handleIgnoredAbnormalOverlaySummary(int issueCount,
            int overlayCreatedCount,
            int overlaySkippedCount);

    signals:
        void signalActionDesignDiagramBlockOpened(const VLNV& vlnv);
        void signalActionDesignDiagramToolVerilogGenerator(const VLNV& designVlnv);
        void signalActionDesignDiagramToolAutoConnector(
            SchematicComponentBlockItem* firstItem,
            const QString& componentInstanceId,
            const QString& blockTitle,
            const QString& componentVlnv,
            const QString& topComponentVlnv,
            const QString& viewName,
            const QString& designVlnv);
        void signalActionDesignDiagramCorrectionRequested(
            const QString& errorCode,
            const QString& targetKind,
            const QString& targetId,
            const QString& message);

    public:
        virtual bool save() override;

    private:
        void initializeBaseLayout();
        void runPreOpenAbnormalValidation();
        bool handlePreOpenAbnormalDecision();
        void appendVisibleNoticeAfterDocumentRegistration(const QString& message);
        void appendVisibleNoticeBeforeDocumentRegistration(const QString& message);
        //void logAbnormalBoundaryGuard() const;
        //void logPhase9C5ScopeReady() const;
        void applyDesignDiagramColorProfile();
        void logReceiverSideNativeAdapterValidation(
            SchematicComponentBlockItem* firstItem,
            const QString& componentInstanceId,
            const QString& blockTitle,
            const QString& componentVlnv,
            const QString& topComponentVlnv,
            const QString& viewName,
            const QString& designVlnv);

        //QString getVisibleNameForComponentItem(ComponentItem* item) const;
        //ConnectionEndpoint* getEndPointFromComponentItem(AutoConnectorItem* connectorItem);

    private:
        //QVBoxLayout* mainLayout_;
        DesignDetailView* designDetailView_;
        SchematicDl1OpenContext dl1OpenContext_;
        SchematicDesignAbnormalValidationResult abnormalValidationResult_;
        SchematicDesignDiagramColorProfile colorProfile_;




        // NOTE : DEV TEST FEATURE
    private:
        void showSchematicComponentInstanceEditor(
            const SchematicSelectionTargetRef& target,
            QSharedPointer<AL_IPXACTModels::ComponentInstance> componentInstance,
            QSharedPointer<const AL_IPXACTModels::Component> component);
        void clearSchematicComponentInstanceEditor();
        void onComponentInstanceEditorCloseRequested();
        void showSchematicConnectionEditor(const SchematicSelectionTargetRef& target, const SchematicConnectionRecord& connectionRecord);
        void clearSchematicConnectionEditor();
        void onSchematicConnectionEditorCloseRequested();

    private:
        QHBoxLayout* mainLayout_;

        static const QString kComponentInstanceEditorId;
        static const QString kConnectionEditorId;

        SchematicEditorSidePanel* editorSidePanel_;
        SchematicComponentInstanceEditor* schematicComponentInstanceEditor_;
        QString schematicComponentInstanceEditorId_;
        SchematicConnectionEditor* schematicConnectionEditor_;
        QString schematicConnectionEditorId_;

        //ComponentItemAutoConnector* autoConnectorDevList_;

    protected:
        //void resizeEvent(QResizeEvent* event) override;

    private slots:
        void onComponentInstanceSelected(const SchematicSelectionTargetRef& target);
        void onComponentInstanceSelectionCleared();

        void onConnectionSelected(const SchematicSelectionTargetRef& target);
        void onConnectionSelectionCleared();

        void onComponentInstanceParameterChanged(
            const QString& componentInstanceId,
            const QString& parameterId,
            const QString& value);

        void openSchematicAutoConnector(const SchematicAutoConnectorContext& context);

        void handleSchematicAutoConnectorRequests(const QVector<SchematicConnectionCreateRequest>& requests);
    };
}



