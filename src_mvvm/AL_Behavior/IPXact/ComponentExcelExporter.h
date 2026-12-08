#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior_IPXact.h>

namespace QXlsx
{
    class Document;
}

namespace AL_Behavior
{
    namespace IPXact
    {
        /*!
         * Writes Component Editor–compatible multi-sheet Export.xlsx from a Component model.
         * Added: 09.09.2026
         * Changed: 10.09.2026 — AL_BEHAVIOR_EXPORT for CompEditor Port map Excel import link.
         */
        class AL_BEHAVIOR_EXPORT ComponentExcelExporter
        {
        public:
            /*!
             * Merge-export all CompEditor sheets into outputPath (load existing file when present).
             * Added: 09.09.2026
             *
             * @param [in] component Component document to export.
             * @param [in] outputPath Absolute path for Export.xlsx.
             * @param [in] progress Optional progress callback.
             * @return Export result (success, path, sheet names).
             */
            static AL_Interface::ComponentExcelExportResult Export(
                QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& outputPath,
                std::function<void(int done, int total, QString const& status)> progress);

            /*!
             * Clear-and-replace Parameters/Ports/Bus/Port maps from Export.xlsx sheets.
             * Added: 09.09.2026
             *
             * Does not write the library file; caller persists the mutated component.
             *
             * @param [in] component Component document to import into.
             * @param [in] inputPath Absolute path of Export.xlsx.
             * @param [in] progress Optional progress callback.
             * @return Import result (success, path, sheet names).
             */
            static AL_Interface::ComponentExcelImportResult Import(
                QSharedPointer<AL_IPXACTModels::Component> component,
                QString const& inputPath,
                std::function<void(int done, int total, QString const& status)> progress);

            /*!
             * Import Port_maps_<BusName> sheet into the bus AbstractionType port maps.
             * Added: 10.09.2026
             *
             * Missing sheet is not an error (returns true). Column layout matches CompEditor
             * Port Map Excel export / G-Lib Import All Data.
             *
             * @param [in,out] xlsx Loaded workbook (sheet is selected inside).
             * @param [in] bus Bus interface to fill (first AbstractionType).
             * @param [in] progress Optional progress callback (done/total/status).
             * @return False only on hard failure; true when applied or sheet absent.
             */
            static bool ImportPortMapsSheetForBus(
                QXlsx::Document& xlsx,
                QSharedPointer<AL_IPXACTModels::BusInterface> bus,
                std::function<void(int done, int total, QString const& status)> progress =
                    std::function<void(int, int, QString const&)>());
        };
    }
}
