#include <KactusAPI/BuildOptions.h>
////-----------------------------------------------------------------------------
// File: BusDefinitionUtils.cpp
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Mikko Teuho
// Date: 29.03.2019
//
// Description:
// Utilities for Bus Definitions and abstraction definitions.
//-----------------------------------------------------------------------------

#include "BusDefinitionUtils.h"

namespace
{

//-----
// Function: FindExtendedAbstraction()
// Date: 05.11.2026
// Opens an extends parent from the primary library, then from the fallback library.
// A null interface is skipped. The same pointer is not queried twice.
//-----
QSharedPointer<const AL_IPXACTModels::Document> FindExtendedAbstraction(
    VLNV const& extendVLNV,
    AL_KactusAPI::LibraryInterface* libraryAccess,
    AL_KactusAPI::LibraryInterface* fallbackLibraryAccess)
{
    QSharedPointer<const AL_IPXACTModels::Document> extendDocument;
    if (libraryAccess)
    {
        extendDocument = libraryAccess->getModelReadOnly(extendVLNV);
    }

    if (!extendDocument && fallbackLibraryAccess && fallbackLibraryAccess != libraryAccess)
    {
        extendDocument = fallbackLibraryAccess->getModelReadOnly(extendVLNV);
    }

    return extendDocument;
}

//-----
// Function: CollectExtendedLogicalSignals()
// Changed: 05.11.2026 — Look up each extends parent in the fallback library when
// the primary library does not contain that VLNV. Own ports stay first.
// Date: 29.10.2026
// Copies this document's logical-port pointers, then appends ancestor ports.
// seenVlnvs stops an extends cycle. A missing library document stops the walk.
// The library document's port list is not modified.
//-----
QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> CollectExtendedLogicalSignals(
    QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstraction,
    AL_KactusAPI::LibraryInterface* libraryAccess,
    AL_KactusAPI::LibraryInterface* fallbackLibraryAccess,
    QSet<QString>& seenVlnvs)
{
    // Own ports first, then ancestor ports. Added: 29.10.2026
    QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>> extendedSignals;
    if (!abstraction)
    {
        return extendedSignals;
    }

    // Identity of this document on the current walk. Added: 29.10.2026
    const QString vlnvKey = abstraction->getVlnv().toString();
    if (seenVlnvs.contains(vlnvKey))
    {
        return extendedSignals;
    }
    seenVlnvs.insert(vlnvKey);

    // Logical ports declared on this document. Added: 29.10.2026
    QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortAbstraction>>> ownPorts =
        abstraction->getLogicalPorts();
    if (ownPorts)
    {
        extendedSignals = *ownPorts;
    }

    // Parent abstraction referenced by extends. Added: 29.10.2026
    const VLNV extendVLNV = abstraction->getExtends();
    if (!extendVLNV.isValid() || extendVLNV.getType() != VLNV::ABSTRACTIONDEFINITION)
    {
        return extendedSignals;
    }

    if (seenVlnvs.contains(extendVLNV.toString()) || (!libraryAccess && !fallbackLibraryAccess))
    {
        return extendedSignals;
    }

    // Parent document. Primary library first, then fallback. A miss in both ends the walk.
    // Changed: 05.11.2026 — Fallback library covers a parent stored outside the primary library.
    QSharedPointer<const AL_IPXACTModels::Document> extendDocument =
        FindExtendedAbstraction(extendVLNV, libraryAccess, fallbackLibraryAccess);
    if (!extendDocument)
    {
        return extendedSignals;
    }

    // Parent abstraction whose logical ports are appended after this document. Added: 29.10.2026
    QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> extendAbstraction =
        extendDocument.dynamicCast<const AL_IPXACTModels::AbstractionDefinition>();
    if (!extendAbstraction)
    {
        return extendedSignals;
    }

    extendedSignals.append(
        CollectExtendedLogicalSignals(extendAbstraction, libraryAccess, fallbackLibraryAccess, seenVlnvs));
    return extendedSignals;
}

}

namespace AL_KactusAPI
{

        namespace BusDefinitionUtils
        {

            //-----------------------------------------------------------------------------
            // Function: BusDefinitionUtils::getSystemGroups()
            //-----------------------------------------------------------------------------
            QStringList getSystemGroups(QSharedPointer<const AL_IPXACTModels::BusDefinition> bus,
                AL_KactusAPI::LibraryInterface* libraryAccess)
            {
                QStringList systemGroups = bus->getSystemGroupNames();

                VLNV const extendVLNV = bus->getExtends();
                if (extendVLNV.isValid() && extendVLNV.getType() == VLNV::BUSDEFINITION && extendVLNV != bus->getVlnv())
                {
                    QSharedPointer<const AL_IPXACTModels::Document> extendDocument = libraryAccess->getModelReadOnly(extendVLNV);
                    if (extendDocument)
                    {
                        QSharedPointer<const AL_IPXACTModels::BusDefinition> extendBus = extendDocument.dynamicCast<const AL_IPXACTModels::BusDefinition>();
                        if (extendBus)
                        {
                            for (auto extendedSystem : getSystemGroups(extendBus, libraryAccess))
                            {
                                if (!systemGroups.contains(extendedSystem))
                                {
                                    systemGroups.append(extendedSystem);
                                }
                            }
                        }
                    }
                }

                return systemGroups;
            }

            //-----------------------------------------------------------------------------
            // Function: BusDefinitionUtils::getExtendedLogicalSignals()
            // Changed: 05.11.2026 — Pass the optional fallback library into the extends walk.
            // Changed: 29.10.2026 — Stop when an extends VLNV repeats or the parent
            // document is missing. Own ports stay first. Port objects are shared
            // with the library documents; their port lists are not modified.
            //-----------------------------------------------------------------------------
            QList<QSharedPointer<AL_IPXACTModels::PortAbstraction> > getExtendedLogicalSignals(
                QSharedPointer<const AL_IPXACTModels::AbstractionDefinition> abstraction,
                AL_KactusAPI::LibraryInterface* libraryAccess,
                AL_KactusAPI::LibraryInterface* fallbackLibraryAccess)
            {
                // VLNVs already followed on this walk. Added: 29.10.2026
                QSet<QString> seenVlnvs;
                return CollectExtendedLogicalSignals(
                    abstraction, libraryAccess, fallbackLibraryAccess, seenVlnvs);
            }

        }

} // namespace AL_KactusAPI
