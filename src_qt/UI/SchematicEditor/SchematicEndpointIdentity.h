#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    class SchematicEndpointIdentity
    {
    public:
        enum Mode
        {
            ModeUnknown,
            ModeMaster,
            ModeSlave,
            ModeSystem
        };

        enum Direction
        {
            DirectionUnknown,
            DirectionIn,
            DirectionOut,
            DirectionInOut
        };

        enum OwnerBlockType
        {
            OwnerBlockUnknown,
            OwnerBlockComponent,
            OwnerBlockTopIo
        };

        SchematicEndpointIdentity();

        SchematicEndpointIdentity(
            const QString& portId,
            const QString& ownerBlockId,
            OwnerBlockType ownerBlockType,
            Mode mode,
            Direction direction,
            bool isTopIo);

        QString portId() const;
        QString ownerBlockId() const;
        OwnerBlockType ownerBlockType() const;
        Mode mode() const;
        Direction direction() const;

        bool isTopIo() const;
        bool isComplete() const;
        bool isSameEndpointAs(const SchematicEndpointIdentity& other) const;
        
        Direction normalizedDirectionForValidation() const;

    private:
        QString portId_;
        QString ownerBlockId_;
        OwnerBlockType ownerBlockType_;
        Mode mode_;
        Direction direction_;

        bool isTopIo_;
    };
}



