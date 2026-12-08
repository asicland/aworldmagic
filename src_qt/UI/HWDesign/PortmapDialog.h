//-----------------------------------------------------------------------------
// File: PortmapDialog.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Joni-Matti Maatta
// Date: 10.6.2011
//
// Description:
// Port map dialog.
//-----------------------------------------------------------------------------

#pragma once

class BusInterface;








class PortMapValidator;
class ParameterValidator;





namespace AL_UI
{
    class BusInterfacePortMapTab;

    //-----------------------------------------------------------------------------
    //! PortmapDialog class.
    //-----------------------------------------------------------------------------
    class PortmapDialog : public QDialog
    {
    public:

        /*!
         *  Constructor.
         *
         *      @param [in] library     The library interface.
         *      @param [in] component   The parent component of the bus interface.
         *      @param [in] busIf       The bus interface whose port map will be edited.
         *      @param [in] otherBusIf  The bus interface in the other end of the connection.
         *      @param [in] parent      The owner of this dialog.
         */
        PortmapDialog(AL_KactusAPI::LibraryInterface* library, QSharedPointer<AL_IPXACTModels::Component> component,
                      QSharedPointer<AL_IPXACTModels::BusInterface> busIf, QSharedPointer<AL_IPXACTModels::BusInterface> otherBusIf, QWidget* parent = 0);

        /*!
         *  The destructor.
         */
        ~PortmapDialog();

    public slots:
        void accept();

    private:
        // Disable copying.
        PortmapDialog(PortmapDialog const& rhs);
        PortmapDialog& operator=(PortmapDialog const& rhs);

        //-----------------------------------------------------------------------------
        // Data.
        //-----------------------------------------------------------------------------

        //! Port map editor widget.
        BusInterfacePortMapTab* portmapWidget_;

        //! The bus interface whose port map to edit.
        QSharedPointer<AL_IPXACTModels::BusInterface> busIf_;

        //! The bus interface in the other end of the connection (for validity checks).
        QSharedPointer<AL_IPXACTModels::BusInterface> otherBusIf_;
    };

    //-----------------------------------------------------------------------------

}; // end of 'namespace AL_UI'

