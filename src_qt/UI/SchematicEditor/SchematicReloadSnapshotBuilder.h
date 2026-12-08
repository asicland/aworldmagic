#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicIpxactReloadInput.h>
#include <UI/SchematicEditor/SchematicReloadSnapshot.h>



namespace AL_UI
{
    class SchematicReloadSnapshotBuilder
    {
    public:
        SchematicReloadSnapshot build(const SchematicIpxactReloadInput& input) const;
    };
}



