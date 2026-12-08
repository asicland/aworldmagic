#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace IPXact
    {
        namespace ProjectDesign
        {
            /*!
             * Project Design Component Excel I/O via ComponentExcelExporter (+ Design sheets).
             * Added: 14.09.2026
             * Changed: 17.09.2026 — Export appends Design/DesignCfg sheets via DesignExcelExporter.
             *
             * Same Component sheets as G-Lib. Does not modify G-Lib Behavior.
             */
            class ComponentExcel : public AL_Interface::BehaviorIPXact_ProjectDesignExcel
            {
            private:
                QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;

            public:
                explicit ComponentExcel(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler);

            public:
                QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) override final;
                QString GetAbsolutPath(const VLNV& compVlnv) override final;

                /*!
                 * Bulk-export component + Design/DesignCfg tables to Export.xlsx.
                 * Added: 14.09.2026
                 * Changed: 17.09.2026 — Also writes Design_* / DesignCfg_* when companions exist.
                 */
                AL_Interface::ComponentExcelExportResult ExportComponentToExcel(
                    VLNV const& componentVlnv,
                    QString const& outputPath,
                    std::function<void(int done, int total, QString const& status)> progress) override final;

                /*!
                 * Bulk-import Export.xlsx into the component and write the design file.
                 * Added: 14.09.2026
                 * Changed: 17.09.2026 — Also imports Design_Columns / Design_InterfaceGraphics
                 *   (Headers + TOP_IO order) into companion Design.
                 */
                AL_Interface::ComponentExcelImportResult ImportComponentFromExcel(
                    VLNV const& componentVlnv,
                    QString const& outputPath,
                    std::function<void(int done, int total, QString const& status)> progress) override final;
            };
        }
    }
}
