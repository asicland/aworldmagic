//-----------------------------------------------------------------------------
// File: Extendable.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Esko Pekkarinen
// Date: 11.08.2015
//
// Description:
// Base class for all IP-XACT implementations with vendor extensions.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>



namespace AL_IPXACTModels
{
    class VendorExtension;

//-----------------------------------------------------------------------------
//! Base class for all IP-XACT implementations with vendor extensions.
//-----------------------------------------------------------------------------
//class IPXACTMODELS_EXPORT Extendable
class AL_IPXACTModels_EXPORT Extendable
{
public:

	//! The destructor.
	virtual ~Extendable();
            
    /*!
     *  Gets the vendor extensions for the element.
     *
     *      @return The vendor extensions for the element.
     */
    QSharedPointer<QList<QSharedPointer<VendorExtension> > > getVendorExtensions() const;

protected:

    //! The constructor.
    Extendable();
#ifdef __AL_AWM_MODIFY__
    Extendable(QSharedPointer<VendorExtension> venderExtension);
#endif

    //! Copy constructor.
    Extendable(Extendable const& rhs);

    //! Assignment operation.
    Extendable& operator=(Extendable const& rhs);
    
    /*!
     *  Copies vendor extensions from another element.
     *
     *      @param [in] other   The element to copy extensions from.
     */
    void copyVendorExtensions(Extendable const& other);

    /*!
     *  Get a list of grouped extensions.
     *
     *      @param [in] groupName       Identifier of the extension group.
     *      @param [in] extensionType   Identifier of the extension item.
     *
     *      @return A list of extensions belonging to a group.
     */
    QList<QSharedPointer<VendorExtension> > getGroupedExtensionsByType(QString const& groupName,
        QString const& extensionType) const;

private:

    //! Any vendor extensions for the element.
    QSharedPointer<QList<QSharedPointer<VendorExtension> > > vendorExtensions_;
};

} // namespace AL_IPXACTModels


