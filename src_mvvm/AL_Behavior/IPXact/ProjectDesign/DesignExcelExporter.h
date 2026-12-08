#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior_IPXact.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			/*!
			 * Writes / reads Design / DesignConfiguration sheets in Export.xlsx.
			 * Added: 17.09.2026
			 *
			 * Project Design only. Does not modify shared ComponentExcelExporter.
			 * Changed: 17.09.2026 — Export Design_Columns (diagram Header names);
			 * ImportColumns restores kactus2:columnLayout on the Design document.
			 * Changed: 17.09.2026 — Export/Import Design_InterfaceGraphics (TOP_IO Y order).
			 */
			class DesignExcelExporter
			{
			public:
				DesignExcelExporter() = delete;

				/*!
				 * Append or replace Design_* / DesignCfg_* sheets in outputPath.
				 * Added: 17.09.2026
				 * Changed: 17.09.2026 — Also writes Design_Columns for diagram Headers.
				 * Changed: 17.09.2026 — Also writes Design_InterfaceGraphics for TOP_IO order.
				 *
				 * Loads existing workbook when present (keeps Component sheets).
				 * Null design and/or designCfg skips that document's sheets (not an error).
				 *
				 * @param [in] design Design document, or null to skip Design sheets.
				 * @param [in] designCfg DesignConfiguration document, or null to skip DesignCfg sheets.
				 * @param [in] outputPath Absolute Export.xlsx path.
				 * @param [in] progress Optional progress callback.
				 */
				static AL_Interface::ComponentExcelExportResult Export(
					QSharedPointer<AL_IPXACTModels::Design> design,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg,
					QString const& outputPath,
					std::function<void(int done, int total, QString const& status)> progress);

				/*!
				 * Import Design_Columns and Design_InterfaceGraphics into the Design document.
				 * Added: 17.09.2026
				 * Changed: 17.09.2026 — Also restores TOP_IO InterfaceGraphicsData,
				 * Design_Instances, Design_Interconnections, and Design_AdHocConnections.
				 * Changed: 17.09.2026 — Upserts ConnectionRoute off-page so wires stay hidden.
				 *
				 * Soft-skips each sheet when absent (legacy workbooks).
				 *
				 * @param [in] design Design document to update (must not be null).
				 * @param [in] inputPath Absolute Export.xlsx path.
				 * @param [in] progress Optional progress callback.
				 */
				static AL_Interface::ComponentExcelImportResult ImportLayout(
					QSharedPointer<AL_IPXACTModels::Design> design,
					QString const& inputPath,
					std::function<void(int done, int total, QString const& status)> progress);
			};
		}
	}
}
