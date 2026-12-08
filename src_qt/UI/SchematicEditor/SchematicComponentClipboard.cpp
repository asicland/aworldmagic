#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicComponentClipboard.h>



namespace AL_UI
{
    bool SchematicComponentClipboardEntry::isValid() const
    {
        return !sourceInstanceName.trimmed().isEmpty() && !componentVlnvText.trimmed().isEmpty();
    }

    SchematicComponentClipboardPayload::SchematicComponentClipboardPayload()
    {

    }

    SchematicComponentClipboardPayload::SchematicComponentClipboardPayload(
        const QList<SchematicComponentClipboardEntry>& entries,
        const QPointF& sourceAnchorPos)
        : entries_(entries)
        , sourceAnchorPos_(sourceAnchorPos)
    {

    }

    QList<SchematicComponentClipboardEntry> SchematicComponentClipboardPayload::entries() const
    {
        return entries_;
    }

    QPointF SchematicComponentClipboardPayload::sourceAnchorPos() const
    {
        return sourceAnchorPos_;
    }

    bool SchematicComponentClipboardPayload::isEmpty() const
    {
        return entries_.isEmpty();
    }

    bool SchematicComponentClipboardPayload::isValid() const
    {
        if (isEmpty())
        {
            return false;
        }

        for (const SchematicComponentClipboardEntry& entry : entries_)
        {
            if (!entry.isValid())
            {
                return false;
            }
        }

        return true;
    }

    void SchematicComponentClipboardState::clear()
    {
        payload_ = SchematicComponentClipboardPayload();
    }

    bool SchematicComponentClipboardState::hasData() const
    {
        return payload_.isValid();
    }

    SchematicComponentClipboardPayload SchematicComponentClipboardState::payload() const
    {
        return payload_;
    }

    bool SchematicComponentClipboardState::setPayload(const SchematicComponentClipboardPayload& payload)
    {
        if (!payload.isValid())
        {
            return false;
        }

        payload_ = payload;

        return true;
    }
}
