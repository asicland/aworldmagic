//-----------------------------------------------------------------------------
// File: ComponentInstanceWriter.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Mikko Teuho
// Date: 02.09.2015
//
// Description:
// Writer class for IP-XACT component instance element.
//-----------------------------------------------------------------------------

#pragma once

#include "ComponentInstance.h"






namespace AL_IPXACTModels
{

//-----------------------------------------------------------------------------
//! Writer class for IP-XACT component instance element.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT ComponentInstanceWriter : public CommonItemsWriter
class AL_IPXACTModels_EXPORT ComponentInstanceWriter : public CommonItemsWriter
{
public:

    /*!
     *  The constructor.
     */
    ComponentInstanceWriter();

    /*!
     *  The destructor.
     */
    ~ComponentInstanceWriter();

    /*!
     *  Write the component instance.
     *
     *      @param [in] writer  The used XML writer.
     *      @param [in] design  The selected component instance.
     */
    void writeComponentInstance(QXmlStreamWriter& writer, QSharedPointer<ComponentInstance> instance) const;

private:

    //! No copying allowed.
    ComponentInstanceWriter(ComponentInstanceWriter const& rhs);
    ComponentInstanceWriter& operator=(ComponentInstanceWriter const& rhs);

    /*!
     *  Write a configurable VLNV.
     *
     *      @param [in] writer          The used XML writer.
     *      @param [in] VLNVreference   The configurable VLNV.
     *      @param [in] xmlElementName  The name of the XML element.
     */
    void writeConfigurableVLNVReference(QXmlStreamWriter& writer,
        QSharedPointer<ConfigurableVLNVReference> VLNVreference, QString const& xmlElementName) const;
};

} // namespace AL_IPXACTModels

