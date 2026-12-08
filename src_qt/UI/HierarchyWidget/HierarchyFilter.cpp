#include <UI/BuildOptions.h>
//-----------------------------------------------------------------------------
// File: HierarchyFilter.cpp
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 1.7.2011
//
// Description:
// The class that does the filtering and sorting of items for the library hierarchy view.
//-----------------------------------------------------------------------------

#include "HierarchyFilter.h"

#include <AWorldMagicAPI/LibraryFilter.h>
//#include "hierarchyitem.h"






namespace AL_UI
{

    //-----------------------------------------------------------------------------
    // Function: HierarchyFilter::HierarchyFilter()
    //-----------------------------------------------------------------------------
    HierarchyFilter::HierarchyFilter(AL_KactusAPI::LibraryInterface* libraryAccess, QObject *parent):
    AL_AwmApi::LibraryFilter(libraryAccess, parent)
    {

    }

    //-----------------------------------------------------------------------------
    // Function: HierarchyFilter::filterAcceptsRow()
    //-----------------------------------------------------------------------------
    bool HierarchyFilter::filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const
    {
	    // find the hierarchy item
	    QModelIndex itemIndex = sourceModel()->index(sourceRow, 0, sourceParent);

	    // root item is always ok
	    if (!itemIndex.isValid())
        {
		    return true;
        }

	    AL_KactusAPI::HierarchyItem* item = static_cast<AL_KactusAPI::HierarchyItem*>(itemIndex.internalPointer());

        QSharedPointer<const AL_IPXACTModels::Document> document = getLibraryInterface()->getModelReadOnly(item->getVLNV());
        if (!checkTags(document))
        {
            return false;
        }

        // If no search rules for vlnv are defined then display only non-duplicate children of root.
        if (hasEmptyVLNVfilter() && item->parentIsRoot() && item->isDuplicate())
        {
            return false;
        }

        AL_KactusAPI::HierarchyItem::ObjectType itemType = item->type();
        if (itemType == AL_KactusAPI::HierarchyItem::COMPONENT)
        {
            if (!type().components_)
            {
                return false;
            }
        }

        else if (itemType == AL_KactusAPI::HierarchyItem::CATALOG)
        {
            if (!type().catalogs_)
            {
                return false;
            }
        }

        else if (itemType == AL_KactusAPI::HierarchyItem::APIDEFINITION || itemType == AL_KactusAPI::HierarchyItem::COMDEFINITION)
        {
            if (!type().apis_)
            {
                return false;
            }

            // if SW should not be displayed then this is not shown
            if (!implementation().sw_)
            {
                return false;
            }

        }

        else if (itemType == AL_KactusAPI::HierarchyItem::BUSDEFINITION || itemType == AL_KactusAPI::HierarchyItem::ABSDEFINITION)
        {
            if (!type().buses_)
            {
                return false;
            }
            // if hw should not be displayed then this is not shown
            if (!implementation().hw_)
            {
                return false;
            }
        }

        QSharedPointer<AL_IPXACTModels::Component const> component = item->component();
        if (component)
        {
            // check the filters
            if (!checkFirmness(component) || !checkImplementation(component) || !checkHierarchy(component))
            {
                return false;
            }
        }

        return checkVLNVs(item->getVLNVs());
    }

}; // end of 'namespace AL_UI'