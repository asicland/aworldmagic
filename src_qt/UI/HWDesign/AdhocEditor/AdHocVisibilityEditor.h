//-----------------------------------------------------------------------------
// File: AdHocVisibilityEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 16.2.2012
//
// Description:
// Ad-hoc visibility editor.
//-----------------------------------------------------------------------------

#pragma once

#include "AdHocVisibilityModel.h"

#include <UI/Common/GenericEditProvider.h>

#include <UI/Widgets/vlnvDisplayer/VLNVDisplayer.h>
#include <UI/Widgets/nameGroupBox/NameGroupBox.h>




namespace AL_UI
{
    class IEditProvider;
    class AdHocEnabled;
    class ComponentItem;
    class HWComponentItem;
    class AdHocVisibilityPolicy;

    //-----------------------------------------------------------------------------
    //! Editor to edit the details of a component instance within a design.
    //-----------------------------------------------------------------------------
    class AdHocVisibilityEditor : public QWidget
    {
	    Q_OBJECT

    public:
        /*!
         *  Constructor.
         *
         *      @param [in] parent The parent widget.
         */
	    AdHocVisibilityEditor(QWidget *parent);
	
	    /*!
         *  Destructor.
         */
	    virtual ~AdHocVisibilityEditor();

	    /*!
	     *  Sets the ad-hoc ports visibility data source.
	     *
	     *      @param [in] dataSource      The data source.
         *      @param [in] design          The design containing the data source.
	     *      @param [in] editProvider    The edit provider to use for undo/redo.
	     *      @param [in] lockEditor      If true, the contents cannot be edited.
	     */
	    void setDataSource(AdHocEnabled* dataSource, QSharedPointer<AL_IPXACTModels::Design> design,
            QSharedPointer<IEditProvider> editProvider, bool lockEditor);

    public slots:
        /*!
         *  Hides all information in the editor.
         */
	    void clear();

        /*!
         *  Called when the data source contents have changed.
         */
        void onContentChanged();

    private slots:

    private:
	    // Disable copying.
	    AdHocVisibilityEditor(AdHocVisibilityEditor const& rhs);
	    AdHocVisibilityEditor& operator=(AdHocVisibilityEditor const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

	    //! The data source being edited.
	    AdHocEnabled* dataSource_;

        //! Guard for HWComponentItem data sources (auto-nulls on destruction).
        QPointer<HWComponentItem> _DataSourceItem;

        //! The handler for ad hoc port visibilities.
        QSharedPointer<AdHocVisibilityPolicy> visibilityPolicy_;

        //! The name label.
        QLabel nameLabel_;

	    //! The port ad-hoc visibility table.
        QTableView portAdHocTable_;

        //! The ad-hoc model.
        AdHocVisibilityModel adHocModel_;
    };

}; // end of 'namespace AL_UI'

