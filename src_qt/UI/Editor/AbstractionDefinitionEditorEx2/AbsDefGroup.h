//-----------------------------------------------------------------------------
// File: AbsDefGroup.h
//-----------------------------------------------------------------------------
// Project: AWorldMagic (AbstractionDefinitionEditorEx2)
// Author: Antti Kamppi
// Date: 15.8.2011
//
// Description:
// Editor for the logical ports of an abstraction definition.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>
#include "AbstractionPortsEditor.h"

namespace AL_UI
{
    class VLNVEditor;
    class VLNVDisplayer;
}

namespace AL_UI_ABSDEF_EDITOR
{
    class AbstractionDefinitionPortsSortFilter;

    //-----------------------------------------------------------------------------
    //! Editor for the logical ports of an abstraction definition.
    //-----------------------------------------------------------------------------
    // Changed: 11.09.2026 — AL_UI_EXPORT so Linux CONFIG+=plugin (-fvisibility=hidden)
    // exports the Q_OBJECT vtable used by AbstractionDefinitionEditor in libUI.so.
    class AL_UI_EXPORT AbsDefGroup : public QWidget
    {
	    Q_OBJECT

    public:

	    /*!
         *  The constructor.
         *  Added: 04.09.2026
	     *
         *      @param [in] libraryHandler  Allows access to the library.
         *      @param [in] portInterface   Interface for accessing port abstractions.
         *      @param [in] extendInterface Interface for extended port abstractions.
	     *      @param [in] parent          The owner of the editor.
	     */
	    AbsDefGroup(AL_KactusAPI::LibraryInterface* libraryHandler, AL_KactusAPI::PortAbstractionInterface* portInterface, 
            AL_KactusAPI::PortAbstractionInterface* extendInterface, QWidget *parent);
	
	    /*!
         *  The destructor.
         */
	    ~AbsDefGroup() override = default;

        //! No copying. No assignment.
        AbsDefGroup(const AbsDefGroup& other) = delete;
        AbsDefGroup& operator=(const AbsDefGroup& other) = delete;

	    /*!
         *  Saves the changes made in the editor.
         *  Added: 04.09.2026
         */
	    void save();

	    /*!
         *  Set the abstraction definition for the editor.
         *  Added: 04.09.2026
	     *
	     *      @param [in] absDef  The Abstraction definition to edit.
         */
	    void setAbsDef(QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef);

        /*!
         *  Set the bus definition referenced by the abstraction definition.
         *  Added: 04.09.2026
         *
         *      @param [in] busDefinition   The referenced bus definition.
         */
        void setBusDef(QSharedPointer<AL_IPXACTModels::BusDefinition> busDefinition);

        /*!
         *  Focus the logical port row matching the given name in the wire ports tables.
         *  Changed: 30.10.2026 — Search local, then inherit, then illegal. Clear only the matching tab's name filter.
         *  Added: 04.09.2026
         *
         *      @param [in] logicalPortName Logical port name to select.
         */
        void FocusLogicalPort(QString const& logicalPortName);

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

    private slots:

	    /*!
         *  Handler for changing the description of the abstraction definition.
         */
        void onDescriptionChanged();

        /*!
         *  Handle the change in abstraction definition extend.
         */
        void onExtendChanged();

    private:
    
        /*!
         *  Check if the abstraction definition contains transactional ports.
         *
         *      @return True, if the abstraction definition contains any transactional ports.
         */
        bool abstractionContainsTransactionalPorts() const;

        /*!
         *  Setup the extended abstraction definition.
         */
        void setupExtendedAbstraction();

        /*!
         *  Get the extended abstraction definition.
         *
         *       @return The extended abstraction definition.
         */
        QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> getExtendedAbstraction() const;

        /*!
         *  Remove extend port abstractions.
         */
        void removeSignalsFromExtendedDefinition();

        /*!
         *  Extend the contained signals.
         *
         *       @param [in] extendAbstraction  The extended abstraction definition.
         */
        void extendSignals(QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendAbstraction);

        /*!
         *  Sets the editor layout.
         */
        void setupLayout();

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Displays the VLNV of the abstraction definition. Added: 04.09.2026
        AL_UI::VLNVDisplayer* vlnvDisplay_;

        //! Editor for the abstraction definition extend. Added: 04.09.2026
        AL_UI::VLNVEditor* extendEditor_;

        //! Displays the VLNV of the referenced bus definition. Added: 04.09.2026
        AL_UI::VLNVDisplayer* busDisplay_;

        //! Editor for the description of the abstraction definition.
        QPlainTextEdit* descriptionEditor_;

        //! Contains tabs for wire and transactional ports.
        QTabWidget portTabs_;

        //! Interface for accessing port abstractions.
        AL_KactusAPI::PortAbstractionInterface* portInterface_;

        //! Interface for accessing extened port abstractions.
        AL_KactusAPI::PortAbstractionInterface* extendInterface_;

        //! The abstraction definition ports model.
        AbstractionPortsModel* portModel_;

        //! Wire ports written in this abstraction definition. Added: 30.10.2026
        AbstractionPortsEditor* _WirePortsLocalEditor;

        //! Inherited wire ports whose presence is not illegal. Added: 30.10.2026
        AbstractionPortsEditor* _WirePortsInheritEditor;

        //! Inherited wire ports whose presence is illegal. Added: 30.10.2026
        AbstractionPortsEditor* _WirePortsIllegalEditor;

        //! Editor for transactional ports.
        AbstractionPortsEditor* transactionalPortsEditor_;

        //! The edited abstraction definition.
        QSharedPointer<AL_IPXACTModels::AbstractionDefinition> abstraction_ = nullptr;

        //! The library interface.
        AL_KactusAPI::LibraryInterface* libraryHandler_;

    private slots:

        /*!
         * Refresh the three wire-port tab titles from each proxy row count.
         * Added: 30.10.2026
         */
        void slotUpdateWirePortTabTitles();
 
    };

} // namespace AL_UI_ABSDEF_EDITOR

