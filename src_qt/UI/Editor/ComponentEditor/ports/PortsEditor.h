//-----------------------------------------------------------------------------
// File: PortsEditor.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Antti Kamppi
// Date: 31.03.2011
//
// Description:
// Editor to edit the ports of a component.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>




#include <UI/Editor/ComponentEditor/ItemEditor.h>





namespace UI_View
{
    class Base;
}

namespace AL_UI
{
    class MasterPortsEditor;
    class BusInterfaceWizard;

    //-----------------------------------------------------------------------------
    //! Editor to edit the ports of a component.
    //-----------------------------------------------------------------------------
    class PortsEditor : public ItemEditor
    {
	    Q_OBJECT

    public:

	    /*!
	     *  The constructor.
	     *
	     *      @param [in] component               The component being edited.
	     *      @param [in] handler                 The instance that manages the library.
	     *      @param [in] parameterFinder         The parameter finder.
	     *      @param [in] expressionFormatter     The expression formatter.
         *      @param [in] portValidator           Validator used for ports.
         *      @param [in] busInterface            Interface for accessing bus interfaces.
	     *      @param [in] parent                  The owner of this widget.
	     */
	    PortsEditor(QSharedPointer<AL_IPXACTModels::Component> component,
            AL_KactusAPI::LibraryInterface* handler,
            QSharedPointer<AL_KactusAPI::ParameterFinder> parameterFinder,
            QSharedPointer<AL_KactusAPI::ExpressionFormatter> expressionFormatter,
            QSharedPointer<AL_KactusAPI::Validator::PortValidator> portValidator,
            AL_KactusAPI::BusInterfaceInterface* busInterface,
            QWidget *parent = 0);

	    /*!
         *  The destructor.
         */
	    virtual ~PortsEditor() = default;

	    /*!
         *  Check for the validity of the edited ports.
         *
         *      @return True if all ports are in valid state.
         */
	    virtual bool isValid() const;

	    /*!
         *  Reload the information from the model to the editor.
	     */
	    virtual void refresh();

	    /*!
         *  Enable/disable the import/export csv functionality for the view.
	     *
	     *      @param [in] allow If true then import/export is enabled.
	     */
	    void setAllowImportExport(bool allow);

        /*!
         * Apply left-dock Prj-Design tab chrome (top radius 8) to Wire/Transactional tabs.
         * Added: 10.09.2026
         *
         * Used by Import from RTL / Component Wizard Import only; CompEditor Physical
         * Ports must not call this so its default tab look is unchanged.
         */
        void ApplyPrjDockTabStyle();

        /*!
         *  Sets the edited component.
         *
         *      @param [in] component   The component whose ports to edit.
         */
        void setComponent(QSharedPointer<AL_IPXACTModels::Component> component);

        //! No copying.
        PortsEditor(const PortsEditor& other) = delete;
        PortsEditor& operator=(const PortsEditor& other) = delete;

    signals:

        /*!
         *  Emitted when a new interface should be added to the component editor tree view.
         */
        void createInterface();

    protected:

        /*!
         *  Called when the editor is shown.
         */
        virtual void showEvent(QShowEvent* event);

    private slots:

        /*!
         *  Handler for new interface creation for new bus definition.
         *
         *      @param [in] selectedPorts   Ports to be mapped in the interface.
         */
        virtual void onCreateNewInteface(QStringList const& selectedPorts);

        /*!
         *  Handler for new interface creation for existing bus definition.
         *
         *      @param [in] selectedPorts   Ports to be mapped in the interface.
         */
        virtual void onCreateInterface(QStringList const& selectedPorts);

        /*!
         *  Change the vendor extensions of the vendor extensions editor.
         *
         *      @param [in] itemIndex   Index of the selected port.
         */
        void changeExtensionsEditorItem(QModelIndex const& itemIndex);

        /*!
         *  Handles the changing of the help file.
         */
        void changeHelpFile();

        /*!
         *  Handles the redefinition of tab text.
         */
        void redefineTabText();

        /*!
         *  Open Metro Import from RTL dialog and apply imported ports to the live component.
         *  Added: 09.09.2026
         */
        void slotImportFromRtl();

    private:

        /*!
         *  Open the bus interface wizard.
         *
         *      @param [in] busIf   The new bus interface.
         *      @param [in] wizard  The selected interface wizard.
         */
        void openBusInterfaceWizard(QSharedPointer<AL_IPXACTModels::BusInterface> busIf, BusInterfaceWizard* wizard);

        /*!
         *  Connect the signals.
         */
        void connectSignals();

        /*!
         *  Get the name for the tab.
         *
         *      @param [in] tabName     Basic name of the editor.
         *      @param [in] portCount   Current number of editor ports.
         *
         *      @return The name of the tab combined with the number of ports.
         */
        QString getTabNameWithPortCount(QString const& tabName, int const& portCount) const;

        /*!
         *  Apply Wizard-equivalent import result into the live component and refresh editors.
         *  Added: 09.09.2026
         *
         *      @param [in] importedComponent   Component snapshot from ImportEditor/ImportRunner.
         */
        void ApplyImportedComponent(QSharedPointer<AL_IPXACTModels::Component> importedComponent);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! The component whose ports are being edited.
        QSharedPointer<AL_IPXACTModels::Component> component_; 

	    //! The instance that manages the library.
	    AL_KactusAPI::LibraryInterface* handler_;

        //! Locates parameters of the containing component. Added: 09.09.2026
        QSharedPointer<AL_KactusAPI::ParameterFinder> _ParameterFinder;

        //! Editor for wire ports.
        MasterPortsEditor* wireEditor_;
#ifdef __AL_AWM_MODIFY__
        UI_View::Base* _WirePortsTableSupport;
#endif

        //! Tab page for wire ports (filter container, or wireEditor_ itself). Added: 03.09.2026
        QWidget* _WireTabPage;

        //! Editor for transactional ports.
        MasterPortsEditor* transactionalEditor_;

        //! Tabs for the port editors.
        QTabWidget* portTabs_;

        QSharedPointer<AL_KactusAPI::PortsInterface> portsInterface_;

        //! Interface for accessing bus interfaces.
        AL_KactusAPI::BusInterfaceInterface* busInterface_;
    };

}; // end of 'namespace AL_UI'

