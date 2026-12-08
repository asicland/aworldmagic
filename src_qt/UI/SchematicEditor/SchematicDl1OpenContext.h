#pragma once



#include <UI/BuildOptionsH.h>



class AL_KactusAPI::LibraryInterface;



namespace AL_UI
{
    struct SchematicDl1OpenContext
    {
        VLNV componentVlnv;

        QString viewName;

        AL_KactusAPI::LibraryInterface* projectLibrary = nullptr;

        bool isValid() const
        {
            return componentVlnv.isValid() && !viewName.trimmed().isEmpty();
        }
    };
}



