//-----------------------------------------------------------------------------
// File: DesignFilter.h
//-----------------------------------------------------------------------------
// Project: AMW
// Author: P.HG
// Date: 04.06.2024
//
// Description:
// The class that does the filtering and sorting of items for the library tree view.
//-----------------------------------------------------------------------------
#pragma once

#include <AWorldMagicAPI/LibraryFilter.h>



namespace AL_ViewModel
{
    namespace Project
    {
        //-----------------------------------------------------------------------------
        //! The class that does the filtering and sorting of items for the library tree view.
        //-----------------------------------------------------------------------------
        class DesignFilter : public AL_AwmApi::LibraryFilter
        {
            Q_OBJECT

        public:

            /*! The constructor
             *
             *      @param [in]  handler    The instance that manages the library.
             *      @param [in]  parent     The owner of this widget.
             *
            */
            DesignFilter(AL_KactusAPI::LibraryInterface* handler, QObject* parent = 0);

            //! The destructor
            virtual ~DesignFilter() = default;

            //! No copying
            DesignFilter(const DesignFilter& other) = delete;

            //! No assignment
            DesignFilter& operator=(const DesignFilter& other) = delete;

        protected:

            /*! Checks if the row should be shown in the view or not.
             *
             *      @param [in]  sourceRow      Specifies the row number of the item
             *      @param [in]  sourceParent   Specifies the parent of the item.
             *
             *      @return True if item is shown, otherwise false.
            */
            virtual bool filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const override final;

        };

    }


} // end of 'namespace AL_ViewModel'