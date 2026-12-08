#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicEndpointIdentity.h>



namespace AL_UI
{
    SchematicEndpointIdentity::SchematicEndpointIdentity()
        : portId_()
        , ownerBlockId_()
        , ownerBlockType_(OwnerBlockUnknown)
        , mode_(ModeUnknown)
        , direction_(DirectionUnknown)
        , isTopIo_(false)
    {

    }

    SchematicEndpointIdentity::SchematicEndpointIdentity(
        const QString& portId,
        const QString& ownerBlockId,
        OwnerBlockType ownerBlockType,
        Mode mode,
        Direction direction,
        bool isTopIo)
        : portId_(portId)
        , ownerBlockId_(ownerBlockId)
        , ownerBlockType_(ownerBlockType)
        , mode_(mode)
        , direction_(direction)
        , isTopIo_(isTopIo)
    {

    }

    QString SchematicEndpointIdentity::portId() const
    {
        return portId_;
    }

    QString SchematicEndpointIdentity::ownerBlockId() const
    {
        return ownerBlockId_;
    }

    SchematicEndpointIdentity::OwnerBlockType SchematicEndpointIdentity::ownerBlockType() const
    {
        return ownerBlockType_;
    }

    SchematicEndpointIdentity::Mode SchematicEndpointIdentity::mode() const
    {
        return mode_;
    }

    SchematicEndpointIdentity::Direction SchematicEndpointIdentity::direction() const
    {
        return direction_;
    }

    bool SchematicEndpointIdentity::isTopIo() const
    {
        return isTopIo_;
    }

    bool SchematicEndpointIdentity::isComplete() const
    {
        if (portId_.trimmed().isEmpty())
        {
            return false;
        }

        if (ownerBlockId_.trimmed().isEmpty())
        {
            return false;
        }

        if (mode_ == ModeUnknown)
        {
            return false;
        }

        if (direction_ == DirectionUnknown)
        {
            return false;
        }

        if (ownerBlockType_ == OwnerBlockUnknown)
        {
            return false;
        }

        if (isTopIo_ && ownerBlockType_ != OwnerBlockTopIo)
        {
            return false;
        }

        if (!isTopIo_ && ownerBlockType_ == OwnerBlockTopIo)
        {
            return false;
        }

        return true;
    }

    bool SchematicEndpointIdentity::isSameEndpointAs(const SchematicEndpointIdentity& other) const
    {
        return (ownerBlockId_ == other.ownerBlockId_) && (portId_ == other.portId_);
    }

    SchematicEndpointIdentity::Direction SchematicEndpointIdentity::normalizedDirectionForValidation() const
    {
        if (!isTopIo_)
        {
            return direction_;
        }

        switch (direction_)
        {
        case DirectionIn:
            return DirectionOut;
        case DirectionOut:
            return DirectionIn;
        case DirectionInOut:
            return DirectionInOut;
        case DirectionUnknown:
        default:
            return DirectionUnknown;
        }
    }
}