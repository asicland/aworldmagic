#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicIpxactReloadInput.h>



namespace AL_UI
{
    class SchematicIpxactXmlReloadParser
    {
    public:
        SchematicIpxactReloadInput parsePreviewXml(const QString& xmlPreview) const;

    private:
        void validateParsedInput(SchematicIpxactReloadInput* input) const;
    };
}



