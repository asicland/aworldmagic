#include <AL_Behavior/BuildOptions.h>
// Changed: 22.10.2026 — Renamed from ComponentExcel.cpp so the object file
// does not collide with ProjectDesign/ComponentExcel.obj.
#include <AL_Behavior/IPXact/ProjectLibrary/PrjLibComponentExcel.h>
#include <AL_Behavior/IPXact/ComponentExcelExporter.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectLibrary
		{
			ComponentExcel::ComponentExcel(QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
				: _ProjectLibraryHandler(projectLibraryHandler)
			{
			}

			QSharedPointer<AL_IPXACTModels::Component> ComponentExcel::GetComponent(const VLNV& compVlnv)
			{
				if (!_ProjectLibraryHandler || !compVlnv.isValid() || !_ProjectLibraryHandler->contains(compVlnv))
				{
					return QSharedPointer<AL_IPXACTModels::Component>();
				}
				return _ProjectLibraryHandler->getModel(compVlnv).dynamicCast<AL_IPXACTModels::Component>();
			}

			QString ComponentExcel::GetAbsolutPath(const VLNV& compVlnv)
			{
				if (!_ProjectLibraryHandler)
				{
					return QString();
				}
				QString xmlPath = _ProjectLibraryHandler->getPath(compVlnv);
				QFileInfo fileInfo(xmlPath);
				QString directory = fileInfo.absolutePath();
				return directory;
			}

			//-----
			// Function: ComponentExcel::ExportComponentToExcel()
			// Date: 22.10.2026
			// Resolve component + default Export.xlsx path, then write via ComponentExcelExporter.
			//-----
			AL_Interface::ComponentExcelExportResult ComponentExcel::ExportComponentToExcel(
				VLNV const& componentVlnv,
				QString const& outputPath,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::ComponentExcelExportResult result;

				QSharedPointer<AL_IPXACTModels::Component> component = GetComponent(componentVlnv);
				if (!component)
				{
					result.errorMessage = QStringLiteral("Component not found in Project Library: %1")
						.arg(componentVlnv.toString());
					return result;
				}

				QString path = outputPath;
				if (path.isEmpty())
				{
					QString const directory = GetAbsolutPath(componentVlnv);
					if (directory.isEmpty())
					{
						result.errorMessage = QStringLiteral("Component directory is empty for VLNV: %1")
							.arg(componentVlnv.toString());
						return result;
					}
					path = QDir(directory).filePath(QStringLiteral("Export.xlsx"));
				}

				return AL_Behavior::IPXact::ComponentExcelExporter::Export(component, path, progress);
			}

			//-----
			// Function: ComponentExcel::ImportComponentFromExcel()
			// Date: 22.10.2026
			// Resolve component + Export.xlsx, import via ComponentExcelExporter, then save.
			//-----
			AL_Interface::ComponentExcelImportResult ComponentExcel::ImportComponentFromExcel(
				VLNV const& componentVlnv,
				QString const& outputPath,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::ComponentExcelImportResult result;

				QSharedPointer<AL_IPXACTModels::Component> component = GetComponent(componentVlnv);
				if (!component)
				{
					result.errorMessage = QStringLiteral("Component not found in Project Library: %1")
						.arg(componentVlnv.toString());
					return result;
				}

				QString path = outputPath;
				if (path.isEmpty())
				{
					QString const directory = GetAbsolutPath(componentVlnv);
					if (directory.isEmpty())
					{
						result.errorMessage = QStringLiteral("Component directory is empty for VLNV: %1")
							.arg(componentVlnv.toString());
						return result;
					}
					path = QDir(directory).filePath(QStringLiteral("Export.xlsx"));
				}

				result = AL_Behavior::IPXact::ComponentExcelExporter::Import(component, path, progress);
				if (!result.success)
				{
					return result;
				}

				if (!_ProjectLibraryHandler || !_ProjectLibraryHandler->writeModelToFile(component))
				{
					result.success = false;
					result.errorMessage = QStringLiteral("Failed to save component after import: %1")
						.arg(componentVlnv.toString());
					return result;
				}

				return result;
			}
		}
	}
}
