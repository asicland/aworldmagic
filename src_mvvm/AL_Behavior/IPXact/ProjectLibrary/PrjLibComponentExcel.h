#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectLibrary
		{
			/*!
			 * Project Library Component Excel I/O via ComponentExcelExporter.
			 * Changed: 22.10.2026 — Source file is PrjLibComponentExcel so MSBuild does not
			 * emit the same ComponentExcel.obj as ProjectDesign/ComponentExcel.cpp.
			 * Added: 22.10.2026
			 *
			 * Same Component sheets as G-Lib. Does not write Design or DesignConfiguration sheets.
			 */
			class ComponentExcel : public AL_Interface::BehaviorIPXact_ProjectLibraryExcel
			{
			private:
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;

			public:
				explicit ComponentExcel(QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			public:
				QSharedPointer<AL_IPXACTModels::Component> GetComponent(const VLNV& compVlnv) override final;
				QString GetAbsolutPath(const VLNV& compVlnv) override final;

				/*!
				 * Bulk-export component tables to Export.xlsx (CompEditor sheet rules).
				 * Added: 22.10.2026
				 */
				AL_Interface::ComponentExcelExportResult ExportComponentToExcel(
					VLNV const& componentVlnv,
					QString const& outputPath,
					std::function<void(int done, int total, QString const& status)> progress) override final;

				/*!
				 * Bulk-import Export.xlsx into the component and write the library file.
				 * Added: 22.10.2026
				 */
				AL_Interface::ComponentExcelImportResult ImportComponentFromExcel(
					VLNV const& componentVlnv,
					QString const& outputPath,
					std::function<void(int done, int total, QString const& status)> progress) override final;
			};
		}
	}
}
