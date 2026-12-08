#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/SchematicEditor/SchematicIpxactDesignBuildResult.h>
#include <UI/SchematicEditor/SchematicIpxactXmlPreviewResult.h>



namespace AL_UI
{
    class SchematicIpxactXmlPreviewExporter
    {
    public:
        SchematicIpxactXmlPreviewResult exportPreview(
            const SchematicIpxactDesignBuildResult& designBuildResult) const;

    private:
        QString buildAwmSchematicPreviewXml(
            const SchematicIpxactDesignBuildResult& designBuildResult) const;
        QString injectAwmSchematicPreview(const QString& designXml, const QString& awmXml) const;
        int countXmlMarker(const QString& xml, const QString& marker) const;
    };
}



