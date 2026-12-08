#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicMoveUndoCandidate
    {
        QString componentInstanceId;
        QString componentVlnv;
        QString visibleTitle;

        QPointF beforeScenePos;
        QPointF afterScenePos;

        QRectF beforeLayoutRect;
        QRectF afterLayoutRect;

        bool componentBlockExists = false;
        bool undoableCandidate = false;
        bool undone = false;

        bool hasDependentConnections = false;
        int dependentConnectionCount = 0;

        QString blockedReason;
    };

    struct SchematicMoveUndoResult
    {
        bool attempted = false;
        bool applied = false;
        bool blocked = false;
        bool componentMovedBack = false;
        bool wireProjectionDerivedUpdate = false;
        int dependentConnectionCount = 0;
        QString blockedReason;
        QPointF beforeScenePos;
        QPointF afterScenePos;
        QPointF restoredScenePos;
    };
}



