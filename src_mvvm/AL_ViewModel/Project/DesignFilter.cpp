//-----------------------------------------------------------------------------
// File: DesignFilter.cpp
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// The class that does the filtering and sorting of items for the library tree view.
//-----------------------------------------------------------------------------
#include <AL_ViewModel/BuildOptions.h>

#include "DesignFilter.h"

//#include "LibraryItem.h"
//#include "LibraryInterface.h"







namespace AL_ViewModel
{
    namespace Project
    {

        //-----------------------------------------------------------------------------
        // Function: DesignFilter::DesignFilter()
        //-----------------------------------------------------------------------------
        DesignFilter::DesignFilter(AL_KactusAPI::LibraryInterface* handler, QObject* parent) :
            AL_AwmApi::LibraryFilter(handler, parent)
        {

        }

        //-----------------------------------------------------------------------------
        // Function: DesignFilter::filterAcceptsRow()
        //-----------------------------------------------------------------------------
        bool DesignFilter::filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const
        {
            QModelIndex itemIndex = sourceModel()->index(sourceRow, 0, sourceParent);

            // root item is always ok.
            if (!itemIndex.isValid())
            {
                return true;
            }

            AL_KactusAPI::LibraryItem* item = static_cast<AL_KactusAPI::LibraryItem*>(itemIndex.internalPointer());

            // get all vlnvs for the item
            QVector<VLNV> list = item->getVLNVs();

            // if none of the vlnvs match the search rules
            if (!checkVLNVs(list))
            {
                return false;
            }

            AL_KactusAPI::LibraryInterface* libraryAccess = getLibraryInterface();

            for (VLNV const& vlnv : list)
            {
                VLNV::IPXactType documentType = libraryAccess->getDocumentType(vlnv);
                QSharedPointer<AL_IPXACTModels::Document const> document = libraryAccess->getModelReadOnly(vlnv);

                ALOGD("[ProjectDesign] vlnv.getName() = " << vlnv.getName());

                if (vlnv.getName() == "chip_for_roa.design")
                {
                    ALOGD("break");
                }

                if (documentType == VLNV::COMPONENT)
                {
                    if (type().components_)
                    {
                        QSharedPointer<AL_IPXACTModels::Component const> component = document.staticCast<AL_IPXACTModels::Component const>();

                        if (component.isNull() ||
                            (checkImplementation(component) && checkHierarchy(component) &&
                                checkFirmness(component) && checkTags(document)))
                        {
                            return true;
                        }
                    }
                }

                else if (documentType == VLNV::CATALOG)
                {
                    if (type().catalogs_ && (document.isNull() || checkTags(document)))
                    {
                        return true;
                    }
                }

                else if (documentType == VLNV::BUSDEFINITION || documentType == VLNV::ABSTRACTIONDEFINITION)
                {
                    if (type().buses_ && implementation().hw_ && (document.isNull() || checkTags(document)))
                    {
                        return true;
                    }
                }

                else if ((documentType == VLNV::COMDEFINITION || documentType == VLNV::APIDEFINITION))
                {
                    if (type().apis_ && (document.isNull() || checkTags(document)))
                    {
                        return true;
                    }
                }

                else if (documentType == VLNV::DESIGN)
                {
                    QSharedPointer<AL_IPXACTModels::Design> design = libraryAccess->getDesign(vlnv);

                    if ((type().advanced_ || (type().components_ && implementation().sw_ &&
                        (design.isNull() || design->getImplementation() == AL_IPXACTModels::KactusAttribute::SW))) && (design.isNull() || checkTags(document)))
                    {
                        return true;
                    }
                }

                else if (type().advanced_ && (document.isNull() || checkTags(document)))
                {
                    return true;
                }
            }

            return false;
        }

    }

} //end of 'namespace AL_ViewModel'
