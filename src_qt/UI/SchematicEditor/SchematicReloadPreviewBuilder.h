#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicReloadReconstructionResult.h>
#include <UI/SchematicEditor/SchematicReloadSnapshot.h>



namespace AL_UI
{
    class SchematicReloadPreviewBuilder
    {
    public:
        SchematicReloadReconstructionResult buildPreview(const SchematicReloadSnapshot& snapshot) const;
    };
}



