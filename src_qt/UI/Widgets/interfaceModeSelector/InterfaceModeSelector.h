//-----------------------------------------------------------------------------
// File: InterfaceModeSelector.h
//-----------------------------------------------------------------------------
// Project: Kactus 2
// Author: Antti Kamppi
// Date: 15.06.2012
//
// Description:
// The editor to select an interface mode for bus interface within a component.
//-----------------------------------------------------------------------------

#pragma once

#include <UI/BuildOptionsH.h>



namespace AL_UI
{

    //-----------------------------------------------------------------------------
    //! The editor to select an interface mode for bus interface within a component.
    //-----------------------------------------------------------------------------
    class InterfaceModeSelector : public QComboBox
    {
        Q_OBJECT

    public:

        /*!
         *  The constructor.
         *
         *      @param [in] parent          The owner of the editor.
         *      @param [in] mode            The interface mode that is selected at start.
         *      @param [in] showMonitor     If this is true then also "monitor" option is shown.
         *
         * Changed: 10.09.2026 — Undefined mode uses currentIndex -1; items via QStringLiteral.
         */
        InterfaceModeSelector(QWidget* parent, General::InterfaceMode mode = General::INTERFACE_MODE_COUNT,
            bool showMonitor = true);

        /*!
         *  The destructor.
         */
        virtual ~InterfaceModeSelector();

        /*!
         *  Get the currently selected mode.
         *
         *      @return The selected interface mode.
         */
        General::InterfaceMode selected() const;

    public slots:

        /*! Set the selected mode.
         * 
         * This slot does not emit any signals when it is called. 
         *
         *      @param [in] mode The mode to set selected.
        */
        void setMode(const General::InterfaceMode mode);

        /*! Set the selected mode.
         *
         * Calling this slot emits the modeSelected(mode) signal.
         * 
         *      @param [in] modeName The name of the mode. This should be one of the defined in General::INTERFACE_MODE_NAMES
        */
        void setMode(QString const& modeName);

    signals:

        //! Emitted when the selected interface mode changes.
        void modeSelected(General::InterfaceMode mode);

    private:

        //! No copying
        InterfaceModeSelector(const InterfaceModeSelector& other);

        //! No assignment
        InterfaceModeSelector& operator=(const InterfaceModeSelector& other);

        //! Set up the editor.
        void initialize();

        //! If this is true then the "monitor" option is shown in drop down list.
        bool showMonitor_;
    };

}; // end of 'namespace AL_UI'

