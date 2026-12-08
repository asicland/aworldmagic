#include <KactusAPI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: DocumentFileAccess.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 09.02.2018
//
// Description:
// Reading and writing of IP-XACT documents using a standard file system.
//-----------------------------------------------------------------------------


#include "DocumentFileAccess.h"








//-----------------------------------------------------------------------------
// Function: DocumentFileAccess::readDocument()
//-----------------------------------------------------------------------------
QSharedPointer<AL_IPXACTModels::Document> DocumentFileAccess::readDocument(QString const& path)
{
    // Create file handle and use it to read the IP-XACT document into memory.
    QFile file(path);
    file.open(QIODevice::ReadOnly);

    QDomDocument doc;
    if (!doc.setContent(&file))
    {
        file.close();        
        return QSharedPointer<AL_IPXACTModels::Document>();
    }
    file.close();

    VLNV::IPXactType toCreate = VLNV::string2Type(doc.documentElement().nodeName());

    // Create correct type of object.
    if (toCreate == VLNV::ABSTRACTIONDEFINITION)
    {
        AL_IPXACTModels::AbstractionDefinitionReader reader;
        return reader.createAbstractionDefinitionFrom(doc);
    }
    else if (toCreate == VLNV::BUSDEFINITION)
    {
        AL_IPXACTModels::BusDefinitionReader reader;
        return reader.createBusDefinitionFrom(doc);
    }
    else if (toCreate == VLNV::CATALOG)
    {
        AL_IPXACTModels::CatalogReader reader;
        return reader.createCatalogFrom(doc);
    }
    else if (toCreate == VLNV::COMPONENT)
    {
        AL_IPXACTModels::ComponentReader reader;
        return reader.createComponentFrom(doc);
    }
    else if (toCreate == VLNV::DESIGN)
    {
        AL_IPXACTModels::DesignReader reader;
        return reader.createDesignFrom(doc);
    }
    else if (toCreate == VLNV::DESIGNCONFIGURATION)
    {
        AL_IPXACTModels::DesignConfigurationReader reader;
        return reader.createDesignConfigurationFrom(doc);
    }

    else if (toCreate == VLNV::APIDEFINITION)
    {
        AL_IPXACTModels::ApiDefinitionReader reader;
        return reader.createApiDefinitionFrom(doc);
    }
    else if (toCreate == VLNV::COMDEFINITION)
    {
        AL_IPXACTModels::ComDefinitionReader reader;
        return reader.createComDefinitionFrom(doc);
    }
    else
    {
        return QSharedPointer<AL_IPXACTModels::Document>();
    }
}

//-----------------------------------------------------------------------------
// Function: DocumentFileAccess::writeDocument()
//-----------------------------------------------------------------------------
bool DocumentFileAccess::writeDocument(QSharedPointer<AL_IPXACTModels::Document> model, QString const& path)
{
    QFile targetFile(path);
    if (!targetFile.open(QFile::WriteOnly | QFile::Truncate))
    {      
        return false;
    }

    // write the parsed model
    QXmlStreamWriter xmlWriter(&targetFile);
    xmlWriter.setAutoFormatting(true);
    xmlWriter.setAutoFormattingIndent(-1);

    VLNV::IPXactType documentType = model->getVlnv().getType();
    if (documentType == VLNV::ABSTRACTIONDEFINITION)
    {
        AL_IPXACTModels::AbstractionDefinitionWriter writer;
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = model.dynamicCast<AL_IPXACTModels::AbstractionDefinition>();
        writer.writeAbstractionDefinition(xmlWriter, absDef);
    }

    else if (documentType == VLNV::BUSDEFINITION)
    {
        AL_IPXACTModels::BusDefinitionWriter writer;
        QSharedPointer<AL_IPXACTModels::BusDefinition> busDef = model.dynamicCast<AL_IPXACTModels::BusDefinition>();
        writer.writeBusDefinition(xmlWriter, busDef);
    }
    else if (documentType == VLNV::CATALOG)
    {
        AL_IPXACTModels::CatalogWriter writer;
        QSharedPointer<AL_IPXACTModels::Catalog> catalog = model.dynamicCast<AL_IPXACTModels::Catalog>();
        writer.writeCatalog(xmlWriter, catalog);
    }
    else if (documentType == VLNV::COMPONENT)
    {
        AL_IPXACTModels::ComponentWriter writer;
        QSharedPointer<AL_IPXACTModels::Component> component = model.dynamicCast<AL_IPXACTModels::Component>();
        writer.writeComponent(xmlWriter, component);
    }
    else if (documentType == VLNV::DESIGN)
    {
        AL_IPXACTModels::DesignWriter designWriter;
        QSharedPointer<AL_IPXACTModels::Design> design = model.dynamicCast<AL_IPXACTModels::Design>();
        designWriter.writeDesign(xmlWriter, design);
    }

    else if (documentType == VLNV::DESIGNCONFIGURATION)
    {
        AL_IPXACTModels::DesignConfigurationWriter designConfigurationWriter;
        QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConfiguration = model.dynamicCast<AL_IPXACTModels::DesignConfiguration>();
        designConfigurationWriter.writeDesignConfiguration(xmlWriter, designConfiguration);
    }

    else if (documentType == VLNV::APIDEFINITION)
    {
        AL_IPXACTModels::ApiDefinitionWriter apiDefinitionWriter;
        QSharedPointer<AL_IPXACTModels::ApiDefinition> apiDefinition = model.dynamicCast<AL_IPXACTModels::ApiDefinition>();
        apiDefinitionWriter.writeApiDefinition(xmlWriter, apiDefinition);
    }

    else if (documentType == VLNV::COMDEFINITION)
    {
        AL_IPXACTModels::ComDefinitionWriter comDefinitionWriter;
        QSharedPointer<AL_IPXACTModels::ComDefinition> comDefinition = model.dynamicCast<AL_IPXACTModels::ComDefinition>();
        comDefinitionWriter.writeComDefinition(xmlWriter, comDefinition);
    }
    else
    {
        Q_ASSERT_X(false, "DocumentFileAccess::writeDocument().", "Trying to write unknown document type to file.");
        targetFile.close();
        return false;
    }

    targetFile.close();
    return true;
}
