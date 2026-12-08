#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicIpxactReloadInput.h>
#include <UI/SchematicEditor/SchematicIpxactXmlPreviewResult.h>
#include <UI/SchematicEditor/SchematicReloadReconstructionResult.h>
#include <UI/SchematicEditor/SchematicReloadSnapshot.h>
#include <UI/SchematicEditor/SchematicRoundTripProofResult.h>



namespace AL_UI
{
    class SchematicRoundTripProofChecker
    {
    public:
        SchematicRoundTripProofResult check(
            const SchematicIpxactXmlPreviewResult& exportPreview,
            const SchematicIpxactReloadInput& parsedInput,
            const SchematicReloadSnapshot& reloadSnapshot,
            const SchematicReloadReconstructionResult& reconstructionPreview) const;
    };
}



