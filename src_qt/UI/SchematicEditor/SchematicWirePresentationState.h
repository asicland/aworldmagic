#pragma once



#include <UI/BuildOptionsH.h>



namespace AL_UI
{
    struct SchematicWirePresentationState
    {
        bool visible = true;
        bool highlighted = false;
        bool clockHighlighted = false;
        bool resetHighlighted = false;
        bool relatedHighlighted = false;
    };
}