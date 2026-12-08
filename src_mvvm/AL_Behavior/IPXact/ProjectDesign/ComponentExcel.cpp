#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/ComponentExcel.h>
#include <AL_Behavior/IPXact/ComponentExcelExporter.h>
#include <AL_Behavior/IPXact/ProjectDesign/DesignExcelExporter.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				/*!
				 * Strip trailing .design / .designcfg from a Component or companion name.
				 * Added: 17.09.2026
				 */
				QString ComponentBaseName(QString name)
				{
					if (name.endsWith(QStringLiteral(".designcfg")))
					{
						name.chop(QStringLiteral(".designcfg").size());
					}
					else if (name.endsWith(QStringLiteral(".design")))
					{
						name.chop(QStringLiteral(".design").size());
					}
					return name;
				}

				/*!
				 * Resolve DesignCfg then Design companions for a Project Design Component.
				 * Added: 17.09.2026
				 *
				 * Prefer DesignConfigurationInstantiation (CopyToDesign style), then
				 * fallback to baseName+".designcfg" / baseName+".design".
				 */
				void ResolveDesignCompanions(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> handler,
					QSharedPointer<AL_IPXACTModels::Component> component,
					VLNV const& componentVlnv,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration>& designCfgOut,
					QSharedPointer<AL_IPXACTModels::Design>& designOut)
				{
					designCfgOut.clear();
					designOut.clear();
					if (!handler || !component)
					{
						return;
					}

					VLNV designCfgVlnv;
					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation>>>
						instList = component->getDesignConfigurationInstantiations();
					if (instList)
					{
						for (QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> const& inst
							: *instList)
						{
							if (inst.isNull() || inst->getDesignConfigurationReference().isNull())
							{
								continue;
							}
							designCfgVlnv = *inst->getDesignConfigurationReference();
							break;
						}
					}

					QString const baseName = ComponentBaseName(componentVlnv.getName());
					if (!designCfgVlnv.isValid())
					{
						designCfgVlnv = VLNV(
							VLNV::DESIGNCONFIGURATION,
							componentVlnv.getVendor(),
							componentVlnv.getLibrary(),
							baseName + QStringLiteral(".designcfg"),
							componentVlnv.getVersion());
					}

					if (designCfgVlnv.isValid() && handler->contains(designCfgVlnv))
					{
						designCfgOut = handler->getModel(designCfgVlnv)
							.dynamicCast<AL_IPXACTModels::DesignConfiguration>();
					}

					VLNV designVlnv;
					if (designCfgOut)
					{
						designVlnv = designCfgOut->getDesignRef();
					}
					if (!designVlnv.isValid())
					{
						designVlnv = VLNV(
							VLNV::DESIGN,
							componentVlnv.getVendor(),
							componentVlnv.getLibrary(),
							baseName + QStringLiteral(".design"),
							componentVlnv.getVersion());
					}

					if (designVlnv.isValid() && handler->contains(designVlnv))
					{
						designOut = handler->getModel(designVlnv)
							.dynamicCast<AL_IPXACTModels::Design>();
					}
				}
			} // namespace

			//-----
			// Function: ComponentExcel::ComponentExcel()
			// Date: 14.09.2026
			// Bind ProjectDesignHandler for Component Excel path and save.
			//-----
			ComponentExcel::ComponentExcel(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
				: _ProjectDesignHandler(projectDesignHandler)
			{
			}

			//-----
			// Function: ComponentExcel::GetComponent()
			// Date: 14.09.2026
			// Load the Project Design Component document for the VLNV.
			//-----
			QSharedPointer<AL_IPXACTModels::Component> ComponentExcel::GetComponent(const VLNV& compVlnv)
			{
				if (!_ProjectDesignHandler || !compVlnv.isValid() || !_ProjectDesignHandler->contains(compVlnv))
				{
					return QSharedPointer<AL_IPXACTModels::Component>();
				}
				return _ProjectDesignHandler->getModel(compVlnv).dynamicCast<AL_IPXACTModels::Component>();
			}

			//-----
			// Function: ComponentExcel::GetAbsolutPath()
			// Date: 14.09.2026
			// Directory of the Project Design Component XML.
			//-----
			QString ComponentExcel::GetAbsolutPath(const VLNV& compVlnv)
			{
				if (!_ProjectDesignHandler)
				{
					return QString();
				}
				QString xmlPath = _ProjectDesignHandler->getPath(compVlnv);
				QFileInfo fileInfo(xmlPath);
				return fileInfo.absolutePath();
			}

			//-----
			// Function: ComponentExcel::ExportComponentToExcel()
			// Date: 14.09.2026
			// Changed: 17.09.2026 — After Component sheets, append Design/DesignCfg sheets
			//   into the same Export.xlsx via DesignExcelExporter (soft-skip if missing).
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
					result.errorMessage = QStringLiteral("Component not found in Project Design: %1")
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

				result = ComponentExcelExporter::Export(component, path, progress);
				if (!result.success)
				{
					return result;
				}

				QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg;
				QSharedPointer<AL_IPXACTModels::Design> design;
				ResolveDesignCompanions(
					_ProjectDesignHandler, component, componentVlnv, designCfg, design);

				if (!design && !designCfg)
				{
					if (progress)
					{
						progress(0, 1, QStringLiteral("Design/DesignCfg not found; skipped"));
					}
					return result;
				}

				AL_Interface::ComponentExcelExportResult const designResult =
					DesignExcelExporter::Export(design, designCfg, path, progress);
				if (!designResult.success)
				{
					result.success = false;
					result.errorMessage = designResult.errorMessage;
					return result;
				}

				result.sheetNamesWritten.append(designResult.sheetNamesWritten);
				result.outputPath = path;
				return result;
			}

			//-----
			// Function: ComponentExcel::ImportComponentFromExcel()
			// Date: 14.09.2026
			// Resolve component + Export.xlsx, import via ComponentExcelExporter, then save.
			// Changed: 17.09.2026 — Also import Design_Columns / Design_InterfaceGraphics
			//   into companion Design (Headers + TOP_IO order).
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
					result.errorMessage = QStringLiteral("Component not found in Project Design: %1")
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

				result = ComponentExcelExporter::Import(component, path, progress);
				if (!result.success)
				{
					return result;
				}

				if (!_ProjectDesignHandler || !_ProjectDesignHandler->writeModelToFile(component))
				{
					result.success = false;
					result.errorMessage = QStringLiteral("Failed to save component after import: %1")
						.arg(componentVlnv.toString());
					return result;
				}

				QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg;
				QSharedPointer<AL_IPXACTModels::Design> design;
				ResolveDesignCompanions(
					_ProjectDesignHandler, component, componentVlnv, designCfg, design);

				if (design)
				{
					AL_Interface::ComponentExcelImportResult const layoutResult =
						DesignExcelExporter::ImportLayout(design, path, progress);
					if (!layoutResult.success)
					{
						result.success = false;
						result.errorMessage = layoutResult.errorMessage;
						return result;
					}

					result.sheetNamesWritten.append(layoutResult.sheetNamesWritten);

					if (!layoutResult.sheetNamesWritten.isEmpty())
					{
						if (!_ProjectDesignHandler->writeModelToFile(design))
						{
							result.success = false;
							result.errorMessage = QStringLiteral(
								"Failed to save Design after importing layout: %1")
								.arg(design->getVlnv().toString());
							return result;
						}
					}
				}

				return result;
			}
		}
	}
}
