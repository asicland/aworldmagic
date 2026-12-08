//-----------------------------------------------------------------------------
// File: BridgesEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 21.06.2012
//
// Description:
// Editor to edit the transparent bridge-elements within a slave interface mode or indirect interface.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include "BridgesModel.h"
#include <UI/Views/EditableTableView/EditableTableView.h>




namespace AL_UI
{

     //-----------------------------------------------------------------------------
     // Editor to edit the transparent bridge-elements within a slave interface mode or indirect interface.
     //-----------------------------------------------------------------------------
    class BridgesEditor : public QGroupBox
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
         *      @param [in] busInterface    Interface for accessing bus interfaces.
	     *      @param [in] bridges         The bridges to edit in the editor.
	     *      @param [in] parent          The parent of this editor.
         */
        BridgesEditor(AL_KactusAPI::BusInterfaceInterface* busInterface,
            QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > bridges,
            QWidget* parent);

	    /*!
         *  The destructor.
         */
	    virtual ~BridgesEditor();

        /*!
         *  Refresh the bridges in the editor.
         */
        void refresh();

        /*!
         *  Setup the bridges for the editor.
         *
         *      @param [in] newBridges  The new bridges.
         */
        void setupBridges(QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > newBridges);

    signals:

	    /*!
         *  Emitted when the contents of the bridges change.
         */
	    void contentChanged();

    private:
	
        //! No copying. No assignment.
	    BridgesEditor(const BridgesEditor& other);
	    BridgesEditor& operator=(const BridgesEditor& other);

	    //! The view to display the bridges.
        AL_UI_BASE::EditableTableView view_;

	    //! The proxy that does the sorting.
	    QSortFilterProxyModel proxy_;

	    //! Model that manages the bridges.
	    BridgesModel model_;

        //! Interface for accessing transparent bridges.
        AL_KactusAPI::TransparentBridgeInterface* bridgeInterface_;

        //! List of the available transparent bridges.
        QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::TransparentBridge> > > bridges_;
    };

}; // end of 'namespace AL_UI'

