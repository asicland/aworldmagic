#pragma once

//-----------------------------------------------------------------------------
// File: AbstractionPortsEditor.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Mikko Teuho
// Date: 04.06.2018
//
// Description:
// Editor for the ports of an abstraction definition.
//-----------------------------------------------------------------------------

#include <UI/BuildOptionsH.h>
#include "AbstractionPortsView.h"
#include "AbstractionWirePortsSortFilter.h"
#include "LogicalPortColumns.h"

namespace UI_View
{
    class AbsDefWirePortsTableSupport;
}

namespace AL_UI_ABSDEF_EDITOR
{
    class AbstractionPortsDelegate;
    class AbstractionPortsModel;
    class AbstractionDefinitionPortsSortFilter;

    //-----------------------------------------------------------------------------
    //! Editor for the ports of an abstraction definition.
    //-----------------------------------------------------------------------------
    // Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin exports Q_OBJECT vtable/slots.
    class AL_UI_EXPORT AbstractionPortsEditor : public QWidget
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *  Changed: 30.10.2026 — wirePortScope selects local, inherit, or illegal wire rows.
         *     
         *      @param [in] libraryAccess   Interface to the library.
         *      @param [in] portInterface   Interface for accessing port abstractions.
         *      @param [in] portsModel      Model for this editor.
         *      @param [in] type            The type of ports the editor is targeted for: wire or transactional.
         *      @param [in] parent          The owner of the editor.
         *      @param [in] wirePortScope   Wire-row scope. Ignored when type is transactional.
         */
        AbstractionPortsEditor(AL_KactusAPI::LibraryInterface* libraryAccess, AL_KactusAPI::PortAbstractionInterface* portInterface,
            AbstractionPortsModel* portModel,
            LogicalPortColumns::AbstractionType type, QWidget* parent,
            AbstractionWirePortsSortFilter::WirePortScope wirePortScope =
                AbstractionWirePortsSortFilter::WirePortScope::Local);

        /*!
         *  The destructor.
         */
        virtual ~AbstractionPortsEditor() = default;

        /*!
         *  Reset the port abstraction model.
         */
        void resetPortModel();

        /*!
         *  Set the bus definition referenced by the abstraction definition.
         *  Added: 04.09.2026
         *
         *      @param [in] busDefinition   The referenced bus definition.
         */
        void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition);

        /*!
         *  Focus the logical port row matching the given name.
         *  Added: 04.09.2026
         *
         *      @param [in] logicalPortName Logical port name to select.
         */
        void FocusLogicalPort(QString const& logicalPortName);

        /*!
         * Number of wire rows this tab currently shows.
         * Added: 30.10.2026
         *
         * Includes the name filter. Transactional editors return 0.
         *
         * @return Visible proxy rows.
         */
        int VisibleRowCount() const;

        /*!
         * Select the first visible row with this logical port name.
         * Added: 30.10.2026
         *
         * Does not clear the name filter.
         *
         * @param [in] logicalPortName Logical port name shown in the Name column.
         *
         * @return True when a visible row was selected.
         */
        bool SelectVisibleLogicalPort(QString const& logicalPortName);

        /*!
         * True when this wire scope contains the logical port, ignoring the name filter.
         * Added: 30.10.2026
         *
         * @param [in] logicalPortName Logical port name to find.
         *
         * @return True when any in-scope wire row has this name.
         */
        bool ContainsLogicalPort(QString const& logicalPortName) const;

        /*!
         * Clear this tab's logical-name filter and the filter-bar label.
         * Added: 30.10.2026
         */
        void ClearNameFilter();

    private:
        //! No copying. No assignment.
        AbstractionPortsEditor(const AbstractionPortsEditor& other);
        AbstractionPortsEditor& operator=(const AbstractionPortsEditor& other);

        /*!
         *  Sets the editor layout.
         */
        void setupLayout();

   
        /*!
         *  Get a list of the selected indexes.
         *
         *      @return List of the selected indexes.
         */
        QModelIndexList getSelectedIndexes();

        //! Hide columns specific to transactional ports.
        void hideTransactionalColumns();

        //! Hide columns specific to wire ports.
        void hideWireColumns();

        /*!
         * Select and scroll to the first visible row with this logical port name.
         * Added: 29.10.2026
         *
         * @param [in] logicalPortName Logical port name shown in the Name column.
         *
         * @return True when a visible row was selected.
         */
        bool SelectLogicalPort(QString const& logicalPortName);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The table view to display the logical signals
        AbstractionPortsView portView_;

        //! Proxy model for sorting abstract ports.
        AbstractionDefinitionPortsSortFilter* portProxy_;

        //! The model that contains the logical signals of Abstraction Definition.
        AbstractionPortsModel* portModel_;

        //! The item delegate for portView_.
        AbstractionPortsDelegate* portDelegate_;

        //! Wire-port name filter bar. Null on the transactional tab. Added: 29.10.2026
        UI_View::AbsDefWirePortsTableSupport* _WirePortsTableSupport;

        //! Wire proxy that applies the name filter. Null on the transactional tab. Added: 29.10.2026
        AbstractionWirePortsSortFilter* _WirePortProxy;

    signals:

        /*!
         *  Emitted when contents of this editor changes.
         */
        void contentChanged();

        /*!
         *  Emitted when an error should be printed to user.
         */
        void errorMessage(QString const& message);

        /*!
         *  Emitted when a notification should be printed to user.
         */
        void noticeMessage(QString const& message);

        /*!
         *  Inform that a port abstraction has been removed.
         *
         *      @param [in] portName    Name of the removed port abstraction.
         *      @param [in] mode        Mode of the removed port abstraction.
         */
        void portRemoved(QString const& portName, General::InterfaceMode const mode);

        /*!
         * Emitted when this wire tab's visible row count may have changed.
         * Added: 30.10.2026
         */
        void signalVisibleRowsChanged();

    private slots:

        /*!
         *  Handles the adding of new master signals.
         */
        void onAddMaster();

        /*!
         *  Handles the adding of new slave signals.
         */
        void onAddSlave();

        /*!
         *  Handles the adding of new system signals.
         */
        void onAddSystem();

        /*!
         *  Handles the adding of missing system group signals.
         */
        void onAddAllSystems();

        /*!
         * Confirm, then mark every inherited non-illegal wire presence illegal.
         * Added: 17.12.2026
         *
         * No and Esc leave the ports unchanged. Does nothing when no inherited
         * wire row still has a non-illegal presence.
         */
        void slotChangeAllPresenceToIllegal();

    };

} // namespace AL_UI_ABSDEF_EDITOR
