#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicIpxactXmlPreviewResult
    {
        bool success = false;

        int componentInstanceCount = 0;
        int interconnectionCount = 0;
        int activeInterfaceCount = 0;
        int awmSchematicElementCount = 0;

        int xmlLength = 0;

        bool xmlPreviewGenerated = false;
        bool previewFileWritten = false;
        QString previewFilePath;

        bool officialSave = false;
        bool reloadTriggered = false;
        bool undoMutation = false;
        bool ipxactComponentMutation = false;
        bool libraryMutation = false;

        bool designWriterCall = false;
        bool qXmlStreamWriterInScene = false;
        bool sceneDirectXmlWriter = false;
        bool sceneDirectDesignWriter = false;

        QString xmlPreview;
        QStringList warnings;
    };
}



