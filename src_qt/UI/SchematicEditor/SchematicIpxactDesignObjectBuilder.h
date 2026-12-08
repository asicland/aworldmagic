#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicDesignExportSnapshot.h>
#include <UI/SchematicEditor/SchematicIpxactDesignBuildResult.h>



namespace AL_UI
{
    class SchematicIpxactDesignObjectBuilder
    {
    public:
        SchematicIpxactDesignBuildResult build(const SchematicDesignExportSnapshot& snapshot) const;

    private:
        QString invalidConnectionReason(const SchematicExportConnectionSnapshot& connection) const;
    };
}



