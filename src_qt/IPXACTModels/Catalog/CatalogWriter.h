//-----------------------------------------------------------------------------
// File: CatalogWriter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 30.01.2017
//
// Description:
// Writer class for IP-XACT Catalog element.
//-----------------------------------------------------------------------------

#pragma once


namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Writer class for IP-XACT Catalog element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT CatalogWriter : public DocumentWriter
class AL_IPXACTModels_EXPORT CatalogWriter : public DocumentWriter
{
public:

	//! The constructor.
	CatalogWriter();

	//! The destructor.
	~CatalogWriter();
    
    /*!
     *  Writes the given catalog into XML.
     *
     *      @param [in] writer    The XML writer to use.
     *      @param [in] catalog   The catalog to write.
     */
    void writeCatalog(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

private:

	// Disable copying.
	CatalogWriter(CatalogWriter const& rhs);
	CatalogWriter& operator=(CatalogWriter const& rhs);

    void writeCatalogs(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;
    
    void writeBusDefinitions(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeAbstractionDefinitions(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;
   
    void writeComponents(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeAbstractors(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeDesigns(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeDesignConfigurations(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeGeneratorChains(QXmlStreamWriter& writer, QSharedPointer<Catalog> catalog) const;

    void writeIpxactFileGroup(QXmlStreamWriter &writer, QSharedPointer<QList<QSharedPointer<IpxactFile> > > files,
        QString const& elementName) const;

    void writeIpxactFile(QXmlStreamWriter& writer, QSharedPointer<IpxactFile> ipxactFile) const;

};

} // namespace AL_IPXACTModels

