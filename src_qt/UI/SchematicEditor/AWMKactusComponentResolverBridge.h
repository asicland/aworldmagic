#pragma once



#include <UI/BuildOptionsH.h>



class AL_IPXACTModels::Component;

namespace AL_UI
{
    class AWMKactusComponentResolverBridge
    {
    public:
        static QSharedPointer<AL_IPXACTModels::Component const> resolveReadOnlyComponentDefinition(const VLNV& componentVLNV);
    };
}



