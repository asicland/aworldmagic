#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        /*!
         * Copy Global Library Component/Bus into Global Library (no UI).
         * Added: 13.09.2026
         * Changed: 13.09.2026 — Component copy writes dest Component only (no related buses).
         */
        class CopyGLibToGLib : public AL_Interface::BehaviorIPXact_GlobalLibraryCopy
        {
        private:
            //! Global Library handler for source and dest documents. Added: 13.09.2026
            QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalHandler;

        public:
            /*!
             * Bind the Global Library handler for copy actions.
             * Added: 13.09.2026
             */
            explicit CopyGLibToGLib(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler);

            // Changed: 13.09.2026 — Drop copyInternalBuses; Component XML + fileset only.
            AL_Interface::CopyGLibToGLibResult CopyComponentToGlobalLibrary(
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                std::function<void(int done, int total, QString const& status)> progress) override final;

            AL_Interface::CopyGLibToGLibResult CopyBusToGlobalLibrary(
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                std::function<void(int done, int total, QString const& status)> progress) override final;
        };
    }
}
