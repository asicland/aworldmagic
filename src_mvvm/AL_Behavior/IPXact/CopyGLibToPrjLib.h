#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        /*!
         * Copy Global Library Component/Bus into Project Library (no UI).
         * Added: 11.09.2026
         * Changed: 14.09.2026 — Copy Bus extends ancestors with used buses.
         */
        class CopyGLibToPrjLib : public AL_Interface::BehaviorIPXact_ProjectLibrary
        {
        private:
            //! Global Library handler for source documents. Added: 11.09.2026
            QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _GlobalHandler;
            //! Project Library handler for dest write. Added: 11.09.2026
            QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectHandler;

        public:
            /*!
             * Bind Global and Project library handlers for copy actions.
             * Added: 11.09.2026
             */
            explicit CopyGLibToPrjLib(
                QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
                QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler);

            // Changed: 14.09.2026 — copyInternalBuses also walks Bus extends parents (same VLNV).
            AL_Interface::CopyGLibToPrjLibResult CopyComponentFromGlobalLibrary(
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                bool copyInternalBuses,
                std::function<void(int done, int total, QString const& status)> progress) override final;

            // Changed: 14.09.2026 — Copy extends ancestors at original VLNV before dest Bus.
            AL_Interface::CopyGLibToPrjLibResult CopyBusFromGlobalLibrary(
                VLNV const& srcVlnv,
                VLNV const& destVlnv,
                std::function<void(int done, int total, QString const& status)> progress) override final;
        };
    }
}
