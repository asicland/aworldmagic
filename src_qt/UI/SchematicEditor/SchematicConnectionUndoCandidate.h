#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicConnectionUndoCandidate
    {
        QString connectionId;

        QString sourceComponentInstanceId;
        QString sourceConnectorName;
        QString sourceInterfacePath;

        QString targetComponentInstanceId;
        QString targetConnectorName;
        QString targetInterfacePath;

        bool connectionRecordCreated = false;
        bool designGraphEdgeCreated = false;
        bool wireProjectionCreated = false;

        bool connectionRecordExists = false;
        bool designGraphEdgeExists = false;
        bool wireProjectionExists = false;

        bool undoableCandidate = false;
        bool undone = false;

        QString blockedReason;
    };

    struct SchematicConnectionUndoResult
    {
        bool attempted = false;
        bool applied = false;
        bool blocked = false;
        bool connectionRemoved = false;
        bool connectionRecordRemoved = false;
        bool designGraphEdgeRemoved = false;
        bool wireProjectionRemoved = false;
        QString connectionId;
        QString blockedReason;
    };
}



