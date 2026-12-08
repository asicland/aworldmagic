#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        class GlobalLibrary : public AL_Interface::BehaviorIPXact_GlobalLibrary
        {
        private:
            QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> _libraryHandler;

        public:
            explicit GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler);

        public:
            QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) override final;
            QString GetAbsolutPath(const VLNV& compVlnv) override final;

            /*!
             * Bulk-export component tables to Export.xlsx (CompEditor sheet rules).
             * Added: 09.09.2026
             */
            AL_Interface::ComponentExcelExportResult ExportComponentToExcel(
                VLNV const& componentVlnv,
                QString const& outputPath,
                std::function<void(int done, int total, QString const& status)> progress) override final;

            /*!
             * Bulk-import Export.xlsx into the component and write the library file.
             * Added: 09.09.2026
             */
            AL_Interface::ComponentExcelImportResult ImportComponentFromExcel(
                VLNV const& componentVlnv,
                QString const& outputPath,
                std::function<void(int done, int total, QString const& status)> progress) override final;
        };
    }
}
