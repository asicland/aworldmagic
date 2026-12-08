#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicDesignAbnormalIssue
    {
        QString errorCode;
        QString severity;
        QString targetKind;
        QString targetId;
        QString targetDisplayName;
        QString message;
        QString suggestedAction;

        VLNV relatedComponentVLNV;
        QString relatedBusInterfaceName;
        QString relatedConnectionId;

        QString targetCertainty = QStringLiteral("Exact");
        QString markingRole = QStringLiteral("FaultTarget");
        bool exactFault = true;

        bool navigationAvailable = false;
    };

    struct SchematicDesignAbnormalValidationResult
    {
        QVector<SchematicDesignAbnormalIssue> issues;

        int issueCount = 0;
        int warningIssueCount = 0;
        int errorIssueCount = 0;
        int blockingIssueCount = 0;

        bool validatorRan = false;
        bool openAllowed = true;

        QString source;
        QString designPath;
        QString failureReason;

        bool hasIssues() const
        {
            return issueCount > 0;
        }
    };
}



