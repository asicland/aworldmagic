////-----------------------------------------------------------------------------
// File: BusDefinitionUtils.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.03.2019
//
// Description:
// Utilities for Bus Definitions and abstraction definitions.
//-----------------------------------------------------------------------------

#pragma once

#include <IPXACTModels/BuildOptionsH.h>

namespace AL_KactusAPI
{
    class LibraryInterface;
    class AbstractionDefinition;
    class PortAbstraction;
    class BusDefinition;


    //-----------------------------------------------------------------------------
    //! Utilities for Bus Definitions and abstraction definitions.
    //-----------------------------------------------------------------------------
    namespace BusDefinitionUtils
    {


        /*!
            *  Get a list of the system groups from the selected bus definition.
            *
            *      @param [in] bus             The selected bus definition.
            *      @param [in] libraryAccess   Interface to the library.
            *
            *      @return List of bus definition system groups.
            */
            //    IPXACTMODELS_EXPORT QStringList getSystemGroups(QSharedPointer<const BusDefinition> bus,
        AL_KactusAPI_EXPORT QStringList getSystemGroups(QSharedPointer<const AL_IPXACTModels::BusDefinition> bus,
            AL_KactusAPI::LibraryInterface* libraryAccess);

        /*!
            *  Get a list of the extended port abstractions of the selected abstraction definition.
            *
            *      @param [in] abstraction              The selected abstraction definition.
            *      @param [in] libraryAccess            Interface to the library tried first for each extends parent.
            *      @param [in] fallbackLibraryAccess    Interface tried when the parent is missing from libraryAccess.
            *                                           Null keeps the single-library walk.
            *
            *      @return List of extended port abstractions. Ports of the selected definition come first,
            *              so a nearer declaration wins a name lookup.
            */
        // Changed: 05.11.2026 — Optional fallback library when the extends parent is not in the primary library.
            //    IPXACTMODELS_EXPORT QList<QSharedPointer<PortAbstraction> > getExtendedLogicalSignals(
        AL_KactusAPI_EXPORT QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > getExtendedLogicalSignals(
            QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstraction,
            AL_KactusAPI::LibraryInterface* libraryAccess,
            AL_KactusAPI::LibraryInterface* fallbackLibraryAccess = nullptr);
    }; // namespace BusDefinitionUtils

    

} // namespace AL_IPXACTModels

//-----------------------------------------------------------------------------

