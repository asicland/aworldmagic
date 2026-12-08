//-----------------------------------------------------------------------------
// File: PortMapView.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 31.05.2022
//
// Description:
// A view for bus interface port maps.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>

#include <UI/Views/EditableTableView/EditableTableView.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! A view for bus interface port maps.
    //-----------------------------------------------------------------------------
    class PortMapView : public AL_UI_BASE::EditableTableView
    {
        Q_OBJECT

    public:
   
        /*!
         *  The constructor.
         *
         *      @param [in] portMapInterface    Interface for accessing port maps.
         *      @param [in] parent              The parent widget.
         */
        PortMapView(AL_KactusAPI::PortMapInterface* portMapInterface, QWidget* parent);

        /*!
         *  The destructor.
         */
        ~PortMapView() = default;

        void setModel(QAbstractItemModel* model) override final;

    protected:

        /*!
         *  Handler for context menu events.
         *
         *      @param [in] event   The context menu event.
         */
        virtual void contextMenuEvent(QContextMenuEvent* event) override final;

        /*!
         *  Handler for drag enter events
	     *
	     *      @param [in] event The event object.
         */
	    virtual void dragEnterEvent(QDragEnterEvent* event) override final;

        /*!
         *  Import port maps from the active Excel worksheet.
         *  Added: 09.09.2026
         */
        void ImportModelFromExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Export port maps into the active Excel worksheet.
         *  Added: 09.09.2026
         */
        void ExportModelToExcel(QXlsx::Document& xlsx,
            MetroProgressController* progress = nullptr) override;

        /*!
         *  Name column for import/export progress subtitles.
         *  Added: 09.09.2026
         */
        int ProgressItemNameColumn() const override;

    signals:

        /*!
         *  Automatically create port maps for the selected logical signals.
         *
         *      @param [in] logicalSignals  The selected logical signals.
         */
        void autoConnecteLogicalSignals(QStringList const& logicalSignals);

        /*!
         *  Automatically create port maps for all signals.
         */
        void createAllSignals();

        /*!
         *  Automatically create port maps for required signals.
         */
        void createRequiredSignals();

        /*!
         *  Automatically create port maps for optional signals.
         */
        void createOptionalSignals();

    private slots:

        /*!
         *  Handler for automatically creating port maps for selected logical signals.
         */
        void onAutoConnect();

    private:
   
        // Disable copying.
        PortMapView(PortMapView const& rhs);
        PortMapView& operator=(PortMapView const& rhs);

        /*!
         *  Setup the available context menu actions.
         */
        void setupActions();

        /*!
         *  Clear existing maps then addItem + setData for each imported Excel row.
         *  Added: 09.09.2026
         */
        void ApplyImportedPortMapRows(QList<QStringList> const& rowsToBeAdded,
            QAbstractItemModel* targetModel, MetroProgressController* progress);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The action for automatically connecting logical signals to physical ports.
        QAction autoConnectAction_;

        //! Action for creating port maps from all signals.
        QAction createAllSignalsAction_;

        //! Action for creating port maps from required signals.
        QAction createRequiredSignalsAction_;

        //! Action for creating port maps from optional signals.
        QAction createOptionalSignalsAction_;

        //! Interface for accessing port maps.
        AL_KactusAPI::PortMapInterface* mapInterface_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

