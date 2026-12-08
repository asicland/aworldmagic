#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/DesignExcelExporter.h>

#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#include "xlsxdocument.h"
#include "xlsxformat.h"

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				//! Metro light header format matching CompEditor Excel export. Added: 17.09.2026
				QXlsx::Format CreateHeaderFormat()
				{
					QXlsx::Format headerFormat;
					headerFormat.setFontBold(true);
					headerFormat.setFontSize(10);
					headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
					headerFormat.setPatternBackgroundColor(QColor(240, 240, 240));
					headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
					headerFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
					headerFormat.setTextWrap(true);
					headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
					return headerFormat;
				}

				//! Replaces spaces with '_' and truncates to Excel's 31-char sheet limit. Added: 17.09.2026
				QString SanitizeExcelSheetName(QString const& label)
				{
					QString sheetName = label;
					sheetName.replace(QLatin1Char(' '), QLatin1Char('_'));
					if (sheetName.size() > 31)
					{
						sheetName = sheetName.left(31);
					}
					return sheetName;
				}

				//! Select existing sheet (replace) or create/rename for write. Added: 17.09.2026
				bool EnsureExcelSheet(QXlsx::Document& xlsx, QString const& sheetName)
				{
					if (sheetName.isEmpty())
					{
						return true;
					}

					QStringList const names = xlsx.sheetNames();
					if (names.contains(sheetName))
					{
						if (names.size() == 1)
						{
							QString const tempName = sheetName + QStringLiteral("__tmp");
							if (!xlsx.renameSheet(sheetName, tempName))
							{
								return false;
							}
							if (!xlsx.addSheet(sheetName))
							{
								xlsx.renameSheet(tempName, sheetName);
								return false;
							}
							xlsx.deleteSheet(tempName);
							return xlsx.selectSheet(sheetName);
						}

						xlsx.deleteSheet(sheetName);
						if (!xlsx.addSheet(sheetName))
						{
							return false;
						}
						return xlsx.selectSheet(sheetName);
					}

					if (names.size() == 1 && names.first() == QStringLiteral("Sheet1"))
					{
						if (!xlsx.renameSheet(QStringLiteral("Sheet1"), sheetName))
						{
							return false;
						}
						return xlsx.selectSheet(sheetName);
					}

					if (!xlsx.addSheet(sheetName))
					{
						return false;
					}
					return xlsx.selectSheet(sheetName);
				}

				//! Writes header row 1 and applies row height. Added: 17.09.2026
				void WriteHeaders(QXlsx::Document& xlsx, QStringList const& headers)
				{
					QXlsx::Format const headerFormat = CreateHeaderFormat();
					for (int column = 0; column < headers.size(); ++column)
					{
						xlsx.write(1, column + 1, headers.at(column), headerFormat);
					}
					xlsx.setRowHeight(1, 36.0);
				}

				//! Reports progress when a callback is provided. Added: 17.09.2026
				void ReportProgress(
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QString const& status)
				{
					++done;
					if (progress)
					{
						progress(done, total, status);
					}
				}

				//! Count Design / DesignCfg sheet work units (plus final save). Added: 17.09.2026
				// Changed: 17.09.2026 — Design also exports Design_Columns (diagram Headers).
				// Changed: 17.09.2026 — Design also exports Design_InterfaceGraphics (TOP_IO order).
				int CountExportWorkUnits(
					QSharedPointer<AL_IPXACTModels::Design> design,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg)
				{
					int total = 0;
					if (design)
					{
						total += 5; // Columns, InterfaceGraphics, Instances, Interconnections, AdHoc
					}
					if (designCfg)
					{
						total += 2; // Meta, ViewConfigurations
					}
					++total; // saveAs
					return qMax(total, 1);
				}

				//! Default allowedItems flags by content type (ColumnEditDialog). Added: 17.09.2026
				unsigned int DefaultAllowedItems(AL_IPXACTModels::ColumnTypes::ColumnContentType contentType)
				{
					switch (contentType)
					{
					case AL_IPXACTModels::ColumnTypes::IO:
						return AL_IPXACTModels::ColumnTypes::INTERFACE;
					case AL_IPXACTModels::ColumnTypes::BUSES:
						return AL_IPXACTModels::ColumnTypes::CHANNEL
							| AL_IPXACTModels::ColumnTypes::BRIDGE;
					case AL_IPXACTModels::ColumnTypes::COMPONENTS:
					case AL_IPXACTModels::ColumnTypes::MEMORY:
					case AL_IPXACTModels::ColumnTypes::CUSTOM:
					default:
						return AL_IPXACTModels::ColumnTypes::COMPONENT;
					}
				}

				bool IsTruthyText(QString const& text)
				{
					QString const lower = text.trimmed().toLower();
					return lower == QLatin1String("true")
						|| lower == QLatin1String("1")
						|| lower == QLatin1String("checked");
				}

				//! Diagram hide uses ConnectionRoute::isOffpage(), not Interconnection vendor ext.
				//! Added: 17.09.2026
				bool ResolveRouteOffPage(
					QSharedPointer<AL_IPXACTModels::Design> const& design,
					QString const& connectionName,
					bool fallbackOffPage)
				{
					if (!design || connectionName.isEmpty())
					{
						return fallbackOffPage;
					}
					for (QSharedPointer<AL_IPXACTModels::ConnectionRoute> const& route
						: design->getRoutes())
					{
						if (route && route->name() == connectionName)
						{
							return route->isOffpage();
						}
					}
					return fallbackOffPage;
				}

				//! Create or update Design ConnectionRoute off-page flag (wires hide when true).
				//! Added: 17.09.2026
				void UpsertRouteOffPage(
					QSharedPointer<AL_IPXACTModels::Design> const& design,
					QString const& connectionName,
					bool offPage)
				{
					if (!design || connectionName.isEmpty())
					{
						return;
					}
					for (QSharedPointer<AL_IPXACTModels::ConnectionRoute> const& route
						: design->getRoutes())
					{
						if (route && route->name() == connectionName)
						{
							route->setOffpage(offPage);
							return;
						}
					}
					QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(
						new AL_IPXACTModels::ConnectionRoute(connectionName));
					route->setOffpage(offPage);
					design->addRoute(route);
				}

				//! Map ColumnContentType to Excel text (ColumnEditDialog labels). Added: 17.09.2026
				QString ContentTypeToText(AL_IPXACTModels::ColumnTypes::ColumnContentType contentType)
				{
					switch (contentType)
					{
					case AL_IPXACTModels::ColumnTypes::IO:
						return QStringLiteral("IO");
					case AL_IPXACTModels::ColumnTypes::BUSES:
						return QStringLiteral("Buses");
					case AL_IPXACTModels::ColumnTypes::COMPONENTS:
						return QStringLiteral("Components");
					case AL_IPXACTModels::ColumnTypes::MEMORY:
						return QStringLiteral("Memory");
					case AL_IPXACTModels::ColumnTypes::CUSTOM:
						return QStringLiteral("Custom");
					default:
						return QStringLiteral("Components");
					}
				}

				//! Parse Excel content-type cell (label or numeric enum). Added: 17.09.2026
				AL_IPXACTModels::ColumnTypes::ColumnContentType ParseContentType(QString const& text)
				{
					QString const trimmed = text.trimmed();
					bool ok = false;
					int const asInt = trimmed.toInt(&ok);
					if (ok
						&& asInt >= AL_IPXACTModels::ColumnTypes::IO
						&& asInt <= AL_IPXACTModels::ColumnTypes::CUSTOM)
					{
						return static_cast<AL_IPXACTModels::ColumnTypes::ColumnContentType>(asInt);
					}

					if (trimmed.compare(QStringLiteral("IO"), Qt::CaseInsensitive) == 0)
					{
						return AL_IPXACTModels::ColumnTypes::IO;
					}
					if (trimmed.compare(QStringLiteral("Buses"), Qt::CaseInsensitive) == 0
						|| trimmed.compare(QStringLiteral("BUS"), Qt::CaseInsensitive) == 0)
					{
						return AL_IPXACTModels::ColumnTypes::BUSES;
					}
					if (trimmed.compare(QStringLiteral("Components"), Qt::CaseInsensitive) == 0)
					{
						return AL_IPXACTModels::ColumnTypes::COMPONENTS;
					}
					if (trimmed.compare(QStringLiteral("Memory"), Qt::CaseInsensitive) == 0)
					{
						return AL_IPXACTModels::ColumnTypes::MEMORY;
					}
					if (trimmed.compare(QStringLiteral("Custom"), Qt::CaseInsensitive) == 0)
					{
						return AL_IPXACTModels::ColumnTypes::CUSTOM;
					}
					return AL_IPXACTModels::ColumnTypes::COMPONENTS;
				}

				//! Write Design_Columns sheet (diagram Header names / layout). Added: 17.09.2026
				bool WriteDesignColumnsSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::Design> design,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Design_Columns"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Name")
						<< QStringLiteral("Content type")
						<< QStringLiteral("Allowed items")
						<< QStringLiteral("Width")
						<< QStringLiteral("Position X");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting Design Columns"));

					QMultiMap<unsigned int, QSharedPointer<AL_IPXACTModels::ColumnDesc>> orderedColumns;
					for (QSharedPointer<AL_IPXACTModels::ColumnDesc> const& desc : design->getColumns())
					{
						if (desc)
						{
							orderedColumns.insert(desc->getPosition(), desc);
						}
					}

					int row = 2;
					for (QSharedPointer<AL_IPXACTModels::ColumnDesc> const& desc : orderedColumns)
					{
						xlsx.write(row, 1, desc->name());
						xlsx.write(row, 2, ContentTypeToText(desc->getContentType()));
						xlsx.write(row, 3, static_cast<qulonglong>(desc->getAllowedItems()));
						xlsx.write(row, 4, static_cast<qulonglong>(desc->getWidth()));
						xlsx.write(row, 5, static_cast<qulonglong>(desc->getPosition()));
						++row;
					}

					sheetsWritten << sheetName;
					return true;
				}

				//! Write Design_InterfaceGraphics sheet (TOP_IO positions, Y-ascending). Added: 17.09.2026
				bool WriteDesignInterfaceGraphicsSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::Design> design,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Design_InterfaceGraphics"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Name")
						<< QStringLiteral("Position X")
						<< QStringLiteral("Position Y")
						<< QStringLiteral("Direction X")
						<< QStringLiteral("Direction Y");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting Design Interface Graphics"));

					QMultiMap<qreal, QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData>> orderedByY;
					for (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> const& graphics
						: design->getInterfaceGraphicsData())
					{
						if (!graphics || graphics->getName().trimmed().isEmpty())
						{
							continue;
						}
						orderedByY.insert(graphics->getPosition().y(), graphics);
					}

					int row = 2;
					for (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> const& graphics : orderedByY)
					{
						QPointF const pos = graphics->getPosition();
						QVector2D const direction = graphics->getDirection();
						xlsx.write(row, 1, graphics->getName());
						xlsx.write(row, 2, pos.x());
						xlsx.write(row, 3, pos.y());
						xlsx.write(row, 4, direction.x());
						xlsx.write(row, 5, direction.y());
						++row;
					}

					sheetsWritten << sheetName;
					return true;
				}

				bool IsExcelRowEmpty(QStringList const& row)
				{
					for (QString const& cell : row)
					{
						if (!cell.trimmed().isEmpty())
						{
							return false;
						}
					}
					return true;
				}

				QStringList ReadExcelRow(QXlsx::Document& xlsx, int row, int columnCount)
				{
					QStringList items;
					items.reserve(columnCount);
					for (int column = 1; column <= columnCount; ++column)
					{
						items.append(xlsx.read(row, column).toString());
					}
					return items;
				}

				bool SelectExistingSheet(QXlsx::Document& xlsx, QString const& sheetName)
				{
					if (!xlsx.sheetNames().contains(sheetName))
					{
						return false;
					}
					return xlsx.selectSheet(sheetName);
				}

				//! Write Design_Instances sheet. Added: 17.09.2026
				// Changed: 17.09.2026 — Drop UUID column; instance identity is Instance name + Component VLNV.
				bool WriteDesignInstancesSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::Design> design,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Design_Instances"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Instance name")
						<< QStringLiteral("Display name")
						<< QStringLiteral("Description")
						<< QStringLiteral("Component VLNV")
						<< QStringLiteral("Position X")
						<< QStringLiteral("Position Y")
						<< QStringLiteral("Is present")
						<< QStringLiteral("Draft");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting Design Instances"));

					int row = 2;
					if (design->getComponentInstances())
					{
						for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& inst
							: *design->getComponentInstances())
						{
							if (!inst)
							{
								continue;
							}
							QString componentVlnv;
							if (inst->getComponentRef())
							{
								componentVlnv = inst->getComponentRef()->toString(QStringLiteral(":"));
							}
							QPointF const pos = inst->getPosition();
							xlsx.write(row, 1, inst->getInstanceName());
							xlsx.write(row, 2, inst->getDisplayName());
							xlsx.write(row, 3, inst->getDescription());
							xlsx.write(row, 4, componentVlnv);
							xlsx.write(row, 5, pos.x());
							xlsx.write(row, 6, pos.y());
							xlsx.write(row, 7, inst->getIsPresent());
							xlsx.write(row, 8, inst->isDraft() ? QStringLiteral("true") : QStringLiteral("false"));
							++row;
						}
					}

					sheetsWritten << sheetName;
					return true;
				}

				//! Write one interconnection endpoint row. Added: 17.09.2026
				// Changed: 17.09.2026 — Off page comes from ConnectionRoute (diagram visibility source).
				void WriteInterconnectionEndpointRow(
					QXlsx::Document& xlsx,
					int row,
					QSharedPointer<AL_IPXACTModels::Interconnection> const& conn,
					bool offPage,
					QString const& role,
					QString const& componentRef,
					QString const& busIfRef)
				{
					xlsx.write(row, 1, conn->name());
					xlsx.write(row, 2, conn->displayName());
					xlsx.write(row, 3, conn->description());
					xlsx.write(row, 4, conn->getIsPresent());
					xlsx.write(row, 5, offPage ? QStringLiteral("true") : QStringLiteral("false"));
					xlsx.write(row, 6, role);
					xlsx.write(row, 7, componentRef);
					xlsx.write(row, 8, busIfRef);
				}

				//! Write Design_Interconnections sheet (one row per endpoint). Added: 17.09.2026
				// Changed: 17.09.2026 — Prefer ConnectionRoute::isOffpage() for Off page column.
				bool WriteDesignInterconnectionsSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::Design> design,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Design_Interconnections"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Name")
						<< QStringLiteral("Display name")
						<< QStringLiteral("Description")
						<< QStringLiteral("Is present")
						<< QStringLiteral("Off page")
						<< QStringLiteral("Role")
						<< QStringLiteral("Component ref")
						<< QStringLiteral("Bus IF ref");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting Design Interconnections"));

					int row = 2;
					if (design->getInterconnections())
					{
						for (QSharedPointer<AL_IPXACTModels::Interconnection> const& conn
							: *design->getInterconnections())
						{
							if (!conn)
							{
								continue;
							}

							// Diagram hide uses route off-page; Interconnection vendor ext is often unset.
							bool const offPage = ResolveRouteOffPage(
								design, conn->name(), conn->isOffPage());

							if (conn->getStartInterface())
							{
								WriteInterconnectionEndpointRow(
									xlsx,
									row,
									conn,
									offPage,
									QStringLiteral("start"),
									conn->getStartInterface()->getComponentReference(),
									conn->getStartInterface()->getBusReference());
								++row;
							}

							if (conn->getActiveInterfaces())
							{
								for (QSharedPointer<AL_IPXACTModels::ActiveInterface> const& active
									: *conn->getActiveInterfaces())
								{
									if (!active)
									{
										continue;
									}
									WriteInterconnectionEndpointRow(
										xlsx,
										row,
										conn,
										offPage,
										QStringLiteral("active"),
										active->getComponentReference(),
										active->getBusReference());
									++row;
								}
							}

							if (conn->getHierInterfaces())
							{
								for (QSharedPointer<AL_IPXACTModels::HierInterface> const& hier
									: *conn->getHierInterfaces())
								{
									if (!hier)
									{
										continue;
									}
									WriteInterconnectionEndpointRow(
										xlsx,
										row,
										conn,
										offPage,
										QStringLiteral("hier"),
										QString(),
										hier->getBusReference());
									++row;
								}
							}
						}
					}

					sheetsWritten << sheetName;
					return true;
				}

				//! Write Design_AdHocConnections sheet (one row per port ref). Added: 17.09.2026
				// Changed: 17.09.2026 — Also export Off page from ConnectionRoute (diagram visibility).
				bool WriteDesignAdHocConnectionsSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::Design> design,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("Design_AdHocConnections"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Name")
						<< QStringLiteral("Display name")
						<< QStringLiteral("Description")
						<< QStringLiteral("Tied value")
						<< QStringLiteral("Ref kind")
						<< QStringLiteral("Component ref")
						<< QStringLiteral("Port ref")
						<< QStringLiteral("Off page");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting Design AdHoc Connections"));

					int row = 2;
					if (design->getAdHocConnections())
					{
						for (QSharedPointer<AL_IPXACTModels::AdHocConnection> const& adhoc
							: *design->getAdHocConnections())
						{
							if (!adhoc)
							{
								continue;
							}

							bool const offPage = ResolveRouteOffPage(
								design, adhoc->name(), adhoc->isOffPage());
							QString const offPageText =
								offPage ? QStringLiteral("true") : QStringLiteral("false");

							auto writeRefs = [&](
								QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortReference>>> refs,
								QString const& kind)
							{
								if (!refs)
								{
									return;
								}
								for (QSharedPointer<AL_IPXACTModels::PortReference> const& pref : *refs)
								{
									if (!pref)
									{
										continue;
									}
									xlsx.write(row, 1, adhoc->name());
									xlsx.write(row, 2, adhoc->displayName());
									xlsx.write(row, 3, adhoc->description());
									xlsx.write(row, 4, adhoc->getTiedValue());
									xlsx.write(row, 5, kind);
									xlsx.write(row, 6, pref->getComponentRef());
									xlsx.write(row, 7, pref->getPortRef());
									xlsx.write(row, 8, offPageText);
									++row;
								}
							};

							writeRefs(adhoc->getInternalPortReferences(), QStringLiteral("internal"));
							writeRefs(adhoc->getExternalPortReferences(), QStringLiteral("external"));
						}
					}

					sheetsWritten << sheetName;
					return true;
				}

				//! Write DesignCfg_Meta sheet (one data row). Added: 17.09.2026
				bool WriteDesignCfgMetaSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName = SanitizeExcelSheetName(QStringLiteral("DesignCfg_Meta"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("DesignCfg VLNV")
						<< QStringLiteral("Design ref VLNV");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total, QStringLiteral("Exporting DesignCfg Meta"));

					xlsx.write(2, 1, designCfg->getVlnv().toString());
					xlsx.write(2, 2, designCfg->getDesignRef().toString());

					sheetsWritten << sheetName;
					return true;
				}

				//! Write DesignCfg_ViewConfigurations sheet. Added: 17.09.2026
				bool WriteDesignCfgViewConfigurationsSheet(
					QXlsx::Document& xlsx,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg,
					std::function<void(int, int, QString const&)> const& progress,
					int& done,
					int total,
					QStringList& sheetsWritten)
				{
					QString const sheetName =
						SanitizeExcelSheetName(QStringLiteral("DesignCfg_ViewConfigurations"));
					if (!EnsureExcelSheet(xlsx, sheetName))
					{
						return false;
					}

					QStringList headers;
					headers << QStringLiteral("Instance name")
						<< QStringLiteral("View reference")
						<< QStringLiteral("Is present");
					WriteHeaders(xlsx, headers);
					ReportProgress(progress, done, total,
						QStringLiteral("Exporting DesignCfg View Configurations"));

					int row = 2;
					if (designCfg->getViewConfigurations())
					{
						for (QSharedPointer<AL_IPXACTModels::ViewConfiguration> const& viewCfg
							: *designCfg->getViewConfigurations())
						{
							if (!viewCfg)
							{
								continue;
							}
							xlsx.write(row, 1, viewCfg->getInstanceName());
							xlsx.write(row, 2, viewCfg->getViewReference());
							xlsx.write(row, 3, viewCfg->getIsPresent());
							++row;
						}
					}

					sheetsWritten << sheetName;
					return true;
				}
			} // namespace

			//-----
			// Function: DesignExcelExporter::Export()
			// Date: 17.09.2026
			// Merge Design / DesignCfg sheets into Export.xlsx (load existing workbook).
			// Changed: 17.09.2026 — Write Design_Columns so diagram Headers round-trip with Import.
			// Changed: 17.09.2026 — Write Design_InterfaceGraphics so TOP_IO Y order round-trips.
			//-----
			AL_Interface::ComponentExcelExportResult DesignExcelExporter::Export(
				QSharedPointer<AL_IPXACTModels::Design> design,
				QSharedPointer<AL_IPXACTModels::DesignConfiguration> designCfg,
				QString const& outputPath,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::ComponentExcelExportResult result;
				result.outputPath = outputPath;

				if (outputPath.isEmpty())
				{
					result.errorMessage = QStringLiteral("Output path is empty.");
					return result;
				}

				if (!design && !designCfg)
				{
					result.success = true;
					return result;
				}

				int const total = CountExportWorkUnits(design, designCfg);
				int done = 0;

				QXlsx::Document xlsx(outputPath);
				if (QFile::exists(outputPath))
				{
					if (!xlsx.load())
					{
						result.errorMessage =
							QStringLiteral("Could not open file %1 for writing.").arg(outputPath);
						return result;
					}
				}

				if (design)
				{
					if (!WriteDesignColumnsSheet(xlsx, design, progress, done, total, result.sheetNamesWritten)
						|| !WriteDesignInterfaceGraphicsSheet(
							xlsx, design, progress, done, total, result.sheetNamesWritten)
						|| !WriteDesignInstancesSheet(xlsx, design, progress, done, total, result.sheetNamesWritten)
						|| !WriteDesignInterconnectionsSheet(
							xlsx, design, progress, done, total, result.sheetNamesWritten)
						|| !WriteDesignAdHocConnectionsSheet(
							xlsx, design, progress, done, total, result.sheetNamesWritten))
					{
						result.errorMessage = QStringLiteral("Failed to create or select a Design Excel sheet.");
						return result;
					}
				}

				if (designCfg)
				{
					if (!WriteDesignCfgMetaSheet(
							xlsx, designCfg, progress, done, total, result.sheetNamesWritten)
						|| !WriteDesignCfgViewConfigurationsSheet(
							xlsx, designCfg, progress, done, total, result.sheetNamesWritten))
					{
						result.errorMessage =
							QStringLiteral("Failed to create or select a DesignCfg Excel sheet.");
						return result;
					}
				}

				if (!xlsx.saveAs(outputPath))
				{
					result.errorMessage = QStringLiteral("Could not save file %1.").arg(outputPath);
					return result;
				}

				ReportProgress(progress, done, total, QStringLiteral("Design/DesignCfg export completed"));
				result.success = true;
				return result;
			}

			//-----
			// Function: DesignExcelExporter::ImportLayout()
			// Date: 17.09.2026
			// Restore Design Headers, TOP_IO, Instances, Interconnections, AdHoc.
			// Changed: 17.09.2026 — Renamed from ImportColumns; also imports Design_InterfaceGraphics.
			// Changed: 17.09.2026 — Import Design_Instances for Component placement.
			// Changed: 17.09.2026 — Import Design_Interconnections / Design_AdHocConnections.
			// Changed: 17.09.2026 — Upsert ConnectionRoute off-page so wires stay hidden like original.
			//-----
			AL_Interface::ComponentExcelImportResult DesignExcelExporter::ImportLayout(
				QSharedPointer<AL_IPXACTModels::Design> design,
				QString const& inputPath,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::ComponentExcelImportResult result;
				result.outputPath = inputPath;

				if (!design)
				{
					result.errorMessage = QStringLiteral("Design document is null.");
					return result;
				}
				if (inputPath.isEmpty() || !QFile::exists(inputPath))
				{
					result.errorMessage = QStringLiteral("Import file not found: %1").arg(inputPath);
					return result;
				}

				QXlsx::Document xlsx(inputPath);
				if (!xlsx.load())
				{
					result.errorMessage = QStringLiteral("Could not open file %1 for reading.").arg(inputPath);
					return result;
				}

				int done = 0;
				int const total = 8;
				bool layoutChanged = false;

				QString const columnsSheet = SanitizeExcelSheetName(QStringLiteral("Design_Columns"));
				if (SelectExistingSheet(xlsx, columnsSheet))
				{
					ReportProgress(progress, done, total, QStringLiteral("Importing Design Columns"));

					QList<QSharedPointer<AL_IPXACTModels::ColumnDesc>> const existing = design->getColumns();
					for (QSharedPointer<AL_IPXACTModels::ColumnDesc> const& column : existing)
					{
						design->removeColumn(column);
					}

					int const lastRow = xlsx.dimension().lastRow();
					for (int row = 2; row <= lastRow; ++row)
					{
						QStringList const items = ReadExcelRow(xlsx, row, 5);
						if (IsExcelRowEmpty(items))
						{
							continue;
						}

						QString const name = items.at(0).trimmed();
						if (name.isEmpty())
						{
							continue;
						}

						AL_IPXACTModels::ColumnTypes::ColumnContentType const contentType =
							ParseContentType(items.at(1));
						bool allowedOk = false;
						unsigned int allowedItems = items.at(2).trimmed().toUInt(&allowedOk);
						// Changed: 17.09.2026 — Empty/zero Allowed items would hide Components;
						// fall back to content-type defaults (ColumnEditDialog).
						if (!allowedOk || allowedItems == 0u)
						{
							allowedItems = DefaultAllowedItems(contentType);
						}
						bool widthOk = false;
						unsigned int const width = items.at(3).trimmed().toUInt(&widthOk);
						bool posOk = false;
						unsigned int const position = items.at(4).trimmed().toUInt(&posOk);

						unsigned int const resolvedWidth = widthOk && width > 0
							? width
							: (contentType == AL_IPXACTModels::ColumnTypes::IO
								? AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH
								: AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH);

						QSharedPointer<AL_IPXACTModels::ColumnDesc> column(
							new AL_IPXACTModels::ColumnDesc(
								name,
								contentType,
								allowedItems,
								resolvedWidth));
						column->setWidth(resolvedWidth);
						column->setMinimumWidth(static_cast<int>(resolvedWidth));
						if (posOk)
						{
							column->setPosition(position);
						}
						design->addColumn(column);
					}

					result.sheetNamesWritten << columnsSheet;
					layoutChanged = true;
				}
				else
				{
					ReportProgress(progress, done, total, QStringLiteral("Design Columns skipped (missing)"));
				}

				QString const graphicsSheet = SanitizeExcelSheetName(QStringLiteral("Design_InterfaceGraphics"));
				if (SelectExistingSheet(xlsx, graphicsSheet))
				{
					ReportProgress(progress, done, total, QStringLiteral("Importing Design Interface Graphics"));

					QList<QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData>> const existingGraphics =
						design->getInterfaceGraphicsData();
					for (QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> const& graphics : existingGraphics)
					{
						if (graphics)
						{
							design->removeInterfaceGraphicsData(graphics->getName());
						}
					}

					int const lastRow = xlsx.dimension().lastRow();
					int visualIndex = 0;
					for (int row = 2; row <= lastRow; ++row)
					{
						QStringList const items = ReadExcelRow(xlsx, row, 5);
						if (IsExcelRowEmpty(items))
						{
							continue;
						}

						QString const name = items.at(0).trimmed();
						if (name.isEmpty())
						{
							continue;
						}

						bool xOk = false;
						bool yOk = false;
						qreal const posX = items.at(1).trimmed().toDouble(&xOk);
						qreal const posY = items.at(2).trimmed().toDouble(&yOk);
						bool dirXOk = false;
						bool dirYOk = false;
						qreal const dirX = items.at(3).trimmed().toDouble(&dirXOk);
						qreal const dirY = items.at(4).trimmed().toDouble(&dirYOk);

						// Prefer exported Y; if missing, stack top-to-bottom by Excel row order.
						qreal const resolvedY = yOk
							? posY
							: (AL_UI::GraphicsColumnConstants::MIN_Y_PLACEMENT
								+ static_cast<qreal>(visualIndex) * 40.0);
						qreal const resolvedX = xOk ? posX : 0.0;

						QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphics(
							new AL_IPXACTModels::InterfaceGraphicsData(
								name,
								QPointF(resolvedX, resolvedY),
								QVector2D(
									dirXOk ? dirX : 1.0,
									dirYOk ? dirY : 0.0)));
						design->getVendorExtensions()->append(graphics);
						++visualIndex;
					}

					result.sheetNamesWritten << graphicsSheet;
					layoutChanged = true;
				}
				else
				{
					ReportProgress(progress, done, total, QStringLiteral("Design Interface Graphics skipped (missing)"));
				}

				QString const instancesSheet = SanitizeExcelSheetName(QStringLiteral("Design_Instances"));
				if (SelectExistingSheet(xlsx, instancesSheet))
				{
					ReportProgress(progress, done, total, QStringLiteral("Importing Design Instances"));

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> instances =
						design->getComponentInstances();
					if (!instances)
					{
						instances = QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>>(
							new QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>());
						design->setComponentInstances(instances);
					}

					int const lastRow = xlsx.dimension().lastRow();
					for (int row = 2; row <= lastRow; ++row)
					{
						QStringList const items = ReadExcelRow(xlsx, row, 8);
						if (IsExcelRowEmpty(items))
						{
							continue;
						}

						QString const instanceName = items.at(0).trimmed();
						if (instanceName.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::ComponentInstance> inst =
							design->findComponentInstance(instanceName);
						if (!inst)
						{
							inst = QSharedPointer<AL_IPXACTModels::ComponentInstance>(
								new AL_IPXACTModels::ComponentInstance());
							inst->setInstanceName(instanceName);
							instances->append(inst);
						}

						inst->setDisplayName(items.at(1));
						inst->setDescription(items.at(2));

						QString const vlnvText = items.at(3).trimmed();
						if (!vlnvText.isEmpty())
						{
							QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef(
								new AL_IPXACTModels::ConfigurableVLNVReference(
									VLNV(VLNV::COMPONENT, vlnvText, QStringLiteral(":"))));
							inst->setComponentRef(componentRef);
						}

						bool xOk = false;
						bool yOk = false;
						qreal const posX = items.at(4).trimmed().toDouble(&xOk);
						qreal const posY = items.at(5).trimmed().toDouble(&yOk);
						if (xOk || yOk)
						{
							QPointF pos = inst->getPosition();
							if (xOk)
							{
								pos.setX(posX);
							}
							if (yOk)
							{
								pos.setY(posY);
							}
							inst->setPosition(pos);
						}

						if (!items.at(6).trimmed().isEmpty())
						{
							inst->setIsPresent(items.at(6).trimmed());
						}
						inst->setDraft(IsTruthyText(items.at(7)));
					}

					result.sheetNamesWritten << instancesSheet;
					layoutChanged = true;
				}
				else
				{
					ReportProgress(progress, done, total, QStringLiteral("Design Instances skipped (missing)"));
				}

				QString const interconnectionsSheet =
					SanitizeExcelSheetName(QStringLiteral("Design_Interconnections"));
				if (SelectExistingSheet(xlsx, interconnectionsSheet))
				{
					ReportProgress(progress, done, total, QStringLiteral("Importing Design Interconnections"));

					QMap<QString, QSharedPointer<AL_IPXACTModels::Interconnection>> byName;
					QList<QSharedPointer<AL_IPXACTModels::Interconnection>> ordered;
					//! Off-page per connection name (ConnectionRoute is the diagram source). Added: 17.09.2026
					QMap<QString, bool> offPageByName;

					int const lastRow = xlsx.dimension().lastRow();
					for (int row = 2; row <= lastRow; ++row)
					{
						QStringList const items = ReadExcelRow(xlsx, row, 8);
						if (IsExcelRowEmpty(items))
						{
							continue;
						}

						QString const name = items.at(0).trimmed();
						if (name.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::Interconnection> conn = byName.value(name);
						if (!conn)
						{
							conn = QSharedPointer<AL_IPXACTModels::Interconnection>(
								new AL_IPXACTModels::Interconnection());
							conn->setName(name);
							byName.insert(name, conn);
							ordered.append(conn);
						}

						if (!items.at(1).trimmed().isEmpty())
						{
							conn->setDisplayName(items.at(1).trimmed());
						}
						if (!items.at(2).trimmed().isEmpty())
						{
							conn->setDescription(items.at(2).trimmed());
						}
						if (!items.at(3).trimmed().isEmpty())
						{
							conn->setIsPresent(items.at(3).trimmed());
						}

						// Changed: 17.09.2026 — Track Off page for ConnectionRoute upsert after parse.
						bool const offPage = IsTruthyText(items.at(4));
						offPageByName.insert(name, offPage);
						conn->setOffPage(offPage);

						QString const role = items.at(5).trimmed().toLower();
						QString const componentRef = items.at(6).trimmed();
						QString const busIfRef = items.at(7).trimmed();

						if (role == QLatin1String("start"))
						{
							conn->setStartInterface(
								QSharedPointer<AL_IPXACTModels::ActiveInterface>(
									new AL_IPXACTModels::ActiveInterface(componentRef, busIfRef)));
						}
						else if (role == QLatin1String("active"))
						{
							if (!conn->getActiveInterfaces())
							{
								continue;
							}
							conn->getActiveInterfaces()->append(
								QSharedPointer<AL_IPXACTModels::ActiveInterface>(
									new AL_IPXACTModels::ActiveInterface(componentRef, busIfRef)));
						}
						else if (role == QLatin1String("hier"))
						{
							if (!conn->getHierInterfaces())
							{
								continue;
							}
							conn->getHierInterfaces()->append(
								QSharedPointer<AL_IPXACTModels::HierInterface>(
									new AL_IPXACTModels::HierInterface(busIfRef)));
						}
					}

					// Ensure every interconnection has a start interface (use first active if missing).
					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& conn : ordered)
					{
						if (!conn || conn->getStartInterface())
						{
							continue;
						}
						if (conn->getActiveInterfaces() && !conn->getActiveInterfaces()->isEmpty())
						{
							conn->setStartInterface(conn->getActiveInterfaces()->takeFirst());
						}
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::Interconnection>>> interconnections(
						new QList<QSharedPointer<AL_IPXACTModels::Interconnection>>(ordered));
					design->setInterconnections(interconnections);

					// Changed: 17.09.2026 — HWDesignDiagramEx hides wires via ConnectionRoute::isOffpage().
					for (QSharedPointer<AL_IPXACTModels::Interconnection> const& conn : ordered)
					{
						if (!conn)
						{
							continue;
						}
						UpsertRouteOffPage(
							design, conn->name(), offPageByName.value(conn->name(), false));
					}

					result.sheetNamesWritten << interconnectionsSheet;
					layoutChanged = true;
				}
				else
				{
					ReportProgress(
						progress, done, total, QStringLiteral("Design Interconnections skipped (missing)"));
				}

				QString const adhocSheet = SanitizeExcelSheetName(QStringLiteral("Design_AdHocConnections"));
				if (SelectExistingSheet(xlsx, adhocSheet))
				{
					ReportProgress(progress, done, total, QStringLiteral("Importing Design AdHoc Connections"));

					QMap<QString, QSharedPointer<AL_IPXACTModels::AdHocConnection>> byName;
					QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>> ordered;
					//! Off-page per AdHoc name for ConnectionRoute. Added: 17.09.2026
					QMap<QString, bool> offPageByName;

					int const lastRow = xlsx.dimension().lastRow();
					for (int row = 2; row <= lastRow; ++row)
					{
						// Changed: 17.09.2026 — Column 8 optional Off page (legacy workbooks omit it).
						QStringList const items = ReadExcelRow(xlsx, row, 8);
						if (IsExcelRowEmpty(items))
						{
							continue;
						}

						QString const name = items.at(0).trimmed();
						if (name.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::AdHocConnection> adhoc = byName.value(name);
						if (!adhoc)
						{
							adhoc = QSharedPointer<AL_IPXACTModels::AdHocConnection>(
								new AL_IPXACTModels::AdHocConnection(
									name, items.at(1), items.at(2), items.at(3)));
							byName.insert(name, adhoc);
							ordered.append(adhoc);
						}
						else
						{
							if (!items.at(1).trimmed().isEmpty())
							{
								adhoc->setDisplayName(items.at(1).trimmed());
							}
							if (!items.at(2).trimmed().isEmpty())
							{
								adhoc->setDescription(items.at(2).trimmed());
							}
							if (!items.at(3).trimmed().isEmpty())
							{
								adhoc->setTiedValue(items.at(3).trimmed());
							}
						}

						if (items.size() > 7 && !items.at(7).trimmed().isEmpty())
						{
							bool const offPage = IsTruthyText(items.at(7));
							offPageByName.insert(name, offPage);
							adhoc->setOffPage(offPage);
						}

						QString const kind = items.at(4).trimmed().toLower();
						QString const componentRef = items.at(5).trimmed();
						QString const portRef = items.at(6).trimmed();
						if (portRef.isEmpty())
						{
							continue;
						}

						QSharedPointer<AL_IPXACTModels::PortReference> portReference(
							new AL_IPXACTModels::PortReference(portRef, componentRef));
						if (kind == QLatin1String("external"))
						{
							if (adhoc->getExternalPortReferences())
							{
								adhoc->getExternalPortReferences()->append(portReference);
							}
						}
						else
						{
							if (adhoc->getInternalPortReferences())
							{
								adhoc->getInternalPortReferences()->append(portReference);
							}
						}
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>> adhocs(
						new QList<QSharedPointer<AL_IPXACTModels::AdHocConnection>>(ordered));
					design->setAdHocConnections(adhocs);

					// Changed: 17.09.2026 — Persist AdHoc off-page on ConnectionRoute for diagram hide.
					for (QSharedPointer<AL_IPXACTModels::AdHocConnection> const& adhoc : ordered)
					{
						if (!adhoc || !offPageByName.contains(adhoc->name()))
						{
							continue;
						}
						UpsertRouteOffPage(
							design, adhoc->name(), offPageByName.value(adhoc->name()));
					}

					result.sheetNamesWritten << adhocSheet;
					layoutChanged = true;
				}
				else
				{
					ReportProgress(
						progress, done, total, QStringLiteral("Design AdHoc Connections skipped (missing)"));
				}

				Q_UNUSED(layoutChanged);
				ReportProgress(progress, done, total, QStringLiteral("Design layout import completed"));
				result.success = true;
				return result;
			}
		}
	}
}
