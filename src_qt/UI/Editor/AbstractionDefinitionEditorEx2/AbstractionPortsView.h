//-----------------------------------------------------------------------------
// File: AbstractionPortsView.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Antti Kamppi
// Date: 21.6.2011
//
// Description:
// The view that displays the contents of the BusPortsModel.
//-----------------------------------------------------------------------------
#pragma once

#include <UI/Views/EditableTableView/EditableTableView.h>

namespace AL_UI_ABSDEF_EDITOR
{

    //-----------------------------------------------------------------------------
    //! The view that displays the contents of the BusPortsModel.
    //-----------------------------------------------------------------------------
    // Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable/dtor.
    class AL_UI_EXPORT AbstractionPortsView : public AL_UI_BASE::EditableTableView
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
	     *
	     *      @param [in] parent  The owner of this widget.
         */
        AbstractionPortsView(QWidget* parent);
	
	    /*!
         *  The destructor.
         */
	    virtual ~AbstractionPortsView();

	    /*!
         *  Get list of currently selected indexes.
	     *
	     *      @return The model indexes of the selected items.
         */
	    QModelIndexList selected() const;

        /*!
         * Allow or hide row add, remove, paste, and extend reset.
         * Added: 30.10.2026
         *
         * Inherited wire tabs keep cell edits such as presence, and keep copy.
         *
         * @param [in] structuralEditsEnabled True on the local wire tab and the transactional tab.
         */
        void SetStructuralEditsEnabled(bool structuralEditsEnabled);

        /*!
         * Show the inherit-tab action that marks every inherited wire presence illegal.
         * Added: 17.12.2026
         *
         * Local, illegal, and transactional tabs leave this hidden.
         *
         * @param [in] showChangeAllPresenceToIllegal True only on Wire ports (inherit).
         */
        void SetShowChangeAllPresenceToIllegal(bool showChangeAllPresenceToIllegal);

    protected:

	    //! Handler for context menu events
	    virtual void contextMenuEvent(QContextMenuEvent* e);

    private:
	    //! No copying
        AbstractionPortsView(const AbstractionPortsView& other);

	    //! No assignment
        AbstractionPortsView& operator=(const AbstractionPortsView& other);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Action for adding a master mode for a signal.
        QAction addMasterAction_;

        //! Action for adding a slave mode for a signal.
        QAction addSlaveAction_;

        //! Action for adding a system mode for a signal.
        QAction addSystemAction_;

        //! Action for adding the missing system modes for a signal.
        QAction addAllSystemsAction_;

        //! Action for reloading the extended abstraction definition ports.
        QAction resetExtendPortsAction_;

        //! When false, hide add, remove, paste, and extend reset. Added: 30.10.2026
        bool _StructuralEditsEnabled;

        //! When true, the context menu can mark every inherited wire presence illegal. Added: 17.12.2026
        bool _ShowChangeAllPresenceToIllegal;

        //! Inherit-tab action that marks every inherited wire presence illegal. Added: 17.12.2026
        QAction _ChangeAllPresenceToIllegalAction;

    signals:

        /*!
         *  Emitted when a master mode should be added to the selected signal.
         */
        void addMaster();

        /*!
         *  Emitted when a slave mode should be added to the selected signal.
         */
        void addSlave();

        /*!
         *  Emitted when a system mode should be added to the selected signal.
         */
        void addSystem();

        /*!
         *  Emitted when the missing system group modes should be added to the selected signal.
         */
        void addAllSystems();

        /*!
         *  Emitted when the extend ports need to be reloaded from the extend abstraction definition.
         */
        void resetExtendPorts();

        /*!
         * Ask to mark every inherited non-illegal wire presence illegal.
         * Added: 17.12.2026
         */
        void signalChangeAllPresenceToIllegal();
    };

} // namespace AL_UI_ABSDEF_EDITOR

