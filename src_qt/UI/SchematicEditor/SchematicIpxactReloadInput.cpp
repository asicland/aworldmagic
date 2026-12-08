#include <UI/BuildOptions.h>

#include <UI/SchematicEditor/SchematicIpxactReloadInput.h>



namespace AL_UI
{
    int SchematicIpxactReloadInput::activeInterfaceCount() const
    {
        int count = 0;

        for (const SchematicIpxactReloadInterconnection& interconnection : interconnections)
        {
            count += interconnection.activeInterfaces.size();
        }

        return count;
    }
}
