//-----------------------------------------------------------------------------
// File: ApiDefinitionWriter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Janne Virtanen
// Date: 11.12.2015
//
// Description:
// Writer class for IP-XACT ApiDefinition element.
//-----------------------------------------------------------------------------

#pragma once

#include "ApiDefinition.h"






namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Writer class for IP-XACT ApiDefinition element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT ApiDefinitionWriter : public DocumentWriter
class AL_IPXACTModels_EXPORT ApiDefinitionWriter : public DocumentWriter
{
public:

    /*!
     *  The constructor.
     */
    ApiDefinitionWriter();

    /*!
     *  The destructor.
     */
    ~ApiDefinitionWriter();

    /*!
     *  Write a view to an XML file.
     *
     *      @param [in] writer  The used xml writer.
     *      @param [in] ApiDefinition		The ApiDefinition to be written.
     */
    void writeApiDefinition(QXmlStreamWriter& writer, QSharedPointer<ApiDefinition> apiDefinition) const;

private:

    //! No copying allowed.
    ApiDefinitionWriter(ApiDefinitionWriter const& rhs);
    ApiDefinitionWriter& operator=(ApiDefinitionWriter const& rhs);
};

} // namespace AL_IPXACTModels

