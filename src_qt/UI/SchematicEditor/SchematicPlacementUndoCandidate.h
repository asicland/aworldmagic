#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicPlacementUndoCandidate
    {
        QString componentInstanceId;
        QString componentVlnv;
        QString visibleTitle;

        QPointF scenePos;
        QRectF layoutRect;

        bool componentBlockCreated = false;
        int projectedPortItemCount = 0;

        bool hasDependentConnections = false;
        int dependentConnectionCount = 0;

        bool undoableCandidate = false;
        bool undone = false;

        QString blockedReason;
    };

    struct SchematicPlacementUndoResult
    {
        bool attempted = false;
        bool applied = false;
        bool blocked = false;
        bool componentRemoved = false;
        int projectedPortItemsRemoved = 0;
        int dependentConnectionCount = 0;
        QString blockedReason;
    };
}



