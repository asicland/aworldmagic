//-----------------------------------------------------------------------------
// File: HierarchicalBusInterfaceTableAutoConnector.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 01.03.2019
//
// Description:
// Automatically connects active and hierarchical bus interfaces.
//-----------------------------------------------------------------------------

#pragma once



#include <UI/BuildOptionsH.h>

#include <UI/Common/ComponentItemAutoConnector/BusInterfaceTableAutoConnector.h>



namespace AL_UI
{
    //-----------------------------------------------------------------------------
    //! Automatically connects active and hierarchical bus interfaces.
    //-----------------------------------------------------------------------------
    class HierarchicalBusInterfaceTableAutoConnector : public BusInterfaceTableAutoConnector
    {
    public:

        /*!
         *  The constructor.
         *
         *      @param [in] library     Access to the document library.
         */
        HierarchicalBusInterfaceTableAutoConnector();

        HierarchicalBusInterfaceTableAutoConnector(AL_KactusAPI::LibraryInterface* library);

        /*!
         *  Destructor.
         */
        virtual ~HierarchicalBusInterfaceTableAutoConnector() = default;

        // No copying. No assignments.
        HierarchicalBusInterfaceTableAutoConnector(HierarchicalBusInterfaceTableAutoConnector const& rhs) = delete;
        HierarchicalBusInterfaceTableAutoConnector& operator=(HierarchicalBusInterfaceTableAutoConnector const& rhs) =
            delete;

    private:
        /*!
         *  Get connectible bus interface modes for the selected interface mode.
         *
         *    @param [in] busMode     The selected bus interface mode.
         *
         *    @return List of connectible interface modes.
         */
        virtual QVector<General::InterfaceMode> getCompatibleInterfaceModes(General::InterfaceMode const& busMode)
            const;

        /*!
         *	Find items that are already connected to populate the connection table with.
         *
         *    @param [in] firstInstanceName   The first component.
         *    @param [in] secondInstanceName  The second component.
         *    @param [in] design              The containing design.
         *
         * 	    @return List of item connected item pairs.
         */
        virtual QList<QPair<QString, QString > > findAlreadyConnectedItems(
            QString const& firstInstanceName, QString const& secondInstanceName,
            QSharedPointer<AL_IPXACTModels::Design> design) const override;
    };
} // end of 'namespace AL_UI'



