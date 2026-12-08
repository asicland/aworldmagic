#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicComponentClipboardEntry
    {
        QString sourceInstanceName;
        QString componentVlnvText;
        QPointF sourceScenePos;
        QPointF relativePos;

        bool isValid() const;
    };

    class SchematicComponentClipboardPayload
    {
    public:
        SchematicComponentClipboardPayload();
        SchematicComponentClipboardPayload(const QList<SchematicComponentClipboardEntry>& entries, const QPointF& sourceAnchorPos);

        QList<SchematicComponentClipboardEntry> entries() const;
        QPointF sourceAnchorPos() const;
        bool isEmpty() const;
        bool isValid() const;

    private:
        QList<SchematicComponentClipboardEntry> entries_;
        QPointF sourceAnchorPos_;
    };

    class SchematicComponentClipboardState
    {
    public:
        void clear();
        bool hasData() const;
        SchematicComponentClipboardPayload payload() const;
        bool setPayload(const SchematicComponentClipboardPayload& payload);

    private:
        SchematicComponentClipboardPayload payload_;
    };
}



