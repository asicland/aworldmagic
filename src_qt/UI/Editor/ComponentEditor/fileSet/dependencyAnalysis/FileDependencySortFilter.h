//-----------------------------------------------------------------------------
// File: FileDependencySortFilter.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 22.03.2013
//
// Description:
// Sort filter for the file dependency view.
//-----------------------------------------------------------------------------

#pragma once

#include "FileDependencyGraphView.h"



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! Sort filter for the file dependency view.
    //-----------------------------------------------------------------------------
    class FileDependencySortFilter : public QSortFilterProxyModel
    {
    public:
        /*!
         *  Constructor.
         */
        FileDependencySortFilter(QObject* parent = 0);

        /*!
         *  Destructor.
         */
        ~FileDependencySortFilter();

        /*!
         *  Sets the filters.
         */
        void setFilters(FileDependencyGraphView::DependencyFilters filters);
    
    protected:
        virtual bool filterAcceptsRow(int sourceRow, QModelIndex const& sourceParent) const;

    private:
        // Disable copying.
        FileDependencySortFilter(FileDependencySortFilter const& rhs);
        FileDependencySortFilter& operator=(FileDependencySortFilter const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The dependency graph filters.
        FileDependencyGraphView::DependencyFilters filters_;
    };

}; // end of 'namespace AL_UI'

