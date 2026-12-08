#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXact/ProjectDesign/NewDesign.h>

#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Utils/DesignVerilogModuleName.h>
#include <AL_Comm/Validation/Design/Create.h>

#include <IPXACTModels/Component/BusInterface.h>
#include <IPXACTModels/Component/ComponentInstantiation.h>
#include <IPXACTModels/Component/File.h>
#include <IPXACTModels/Component/FileSet.h>
#include <IPXACTModels/Component/Port.h>
#include <IPXACTModels/Component/PortMap.h>
#include <IPXACTModels/Component/View.h>
#include <IPXACTModels/Design/AdHocConnection.h>
#include <IPXACTModels/Design/ComponentInstance.h>
#include <IPXACTModels/Design/Interconnection.h>
#include <IPXACTModels/Design/PortReference.h>
#include <IPXACTModels/common/ConfigurableElementValue.h>
#include <IPXACTModels/common/ConfigurableVLNVReference.h>
#include <IPXACTModels/common/Parameter.h>
#include <IPXACTModels/kactusExtensions/ConnectionRoute.h>
#include <IPXACTModels/kactusExtensions/InterfaceGraphicsData.h>
#include <UI/Common/graphicsItems/GraphicsColumnConstants.h>

#define VIEW_NAME_hierarchical "hierarchical"

namespace AL_Behavior
{
	namespace IPXact
	{
		namespace ProjectDesign
		{
			namespace
			{
				//! Report progress when callback is set. Added: 17.09.2026
				void ReportProgress(
					std::function<void(int, int, QString const&)> const& progress,
					int done,
					int total,
					QString const& status)
				{
					if (progress)
					{
						progress(done, total, status);
					}
				}

				//! Documents built before columns and wrapper content are applied. Added: 27.10.2026
				struct PreparedDesignDocuments
				{
					bool ok = false;
					QString errorMessage;
					VLNV componentVLNV;
					VLNV designVLNV;
					VLNV designCfgVLNV;
					QString designPath;
					QSharedPointer<AL_IPXACTModels::Component> component;
					QSharedPointer<AL_IPXACTModels::Design> design;
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf;
				};

				//-----
				// Function: PrepareDesignDocuments()
				// Date: 27.10.2026
				// Shared VLNV checks and empty Component / Design / DesignCfg.
				// wrapperLibrary limits the library to subplat0 or subplat1.
				//-----
				PreparedDesignDocuments PrepareDesignDocuments(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& handler,
					VLNV const& componentVlnv,
					bool wrapperLibrary)
				{
					PreparedDesignDocuments prepared;
					if (handler.isNull())
					{
						prepared.errorMessage = QStringLiteral("Project design handler is not available.");
						return prepared;
					}

					VLNV inputVlnv = componentVlnv;
					QString const libraryName = wrapperLibrary
						? AL_Comm::Validation::Design::Create::NormalizeWrapperLibrary(inputVlnv.getLibrary())
						: AL_Comm::Validation::Design::Create::NormalizeLibrary(inputVlnv.getLibrary());
					if (libraryName.isEmpty())
					{
						prepared.errorMessage = wrapperLibrary
							? AL_Comm::Validation::Design::Create::WrapperLibraryNotAllowedMessage()
							: AL_Comm::Validation::Design::Create::Message(
								AL_Comm::Validation::Design::CreateError::LibraryNotAllowed);
						return prepared;
					}

					if (inputVlnv.getVendor().trimmed().isEmpty()
						|| inputVlnv.getName().trimmed().isEmpty()
						|| inputVlnv.getVersion().trimmed().isEmpty())
					{
						prepared.errorMessage = QStringLiteral("Vendor, name, and version must not be empty.");
						return prepared;
					}

					QString baseName = inputVlnv.getName().trimmed();
					if (baseName.endsWith(QStringLiteral(".designcfg")))
					{
						baseName.chop(QStringLiteral(".designcfg").size());
					}
					else if (baseName.endsWith(QStringLiteral(".design")))
					{
						baseName.chop(QStringLiteral(".design").size());
					}

					prepared.componentVLNV = VLNV(
						VLNV::COMPONENT,
						inputVlnv.getVendor(),
						libraryName,
						baseName,
						inputVlnv.getVersion());
					prepared.designVLNV = VLNV(
						VLNV::DESIGN,
						inputVlnv.getVendor(),
						libraryName,
						baseName + QStringLiteral(".design"),
						inputVlnv.getVersion());
					prepared.designCfgVLNV = VLNV(
						VLNV::DESIGNCONFIGURATION,
						inputVlnv.getVendor(),
						libraryName,
						baseName + QStringLiteral(".designcfg"),
						inputVlnv.getVersion());

					if (handler->contains(prepared.componentVLNV)
						|| handler->contains(prepared.designVLNV)
						|| handler->contains(prepared.designCfgVLNV))
					{
						prepared.errorMessage = QStringLiteral(
							"Target VLNV already exists. component/design/designcfg must be new.");
						return prepared;
					}

					prepared.designPath =
						AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(prepared.componentVLNV);
					if (prepared.designPath.trimmed().isEmpty())
					{
						prepared.errorMessage = QStringLiteral("Current project path is empty.");
						return prepared;
					}

					prepared.component = QSharedPointer<AL_IPXACTModels::Component>(
						new AL_IPXACTModels::Component(prepared.componentVLNV));
					prepared.component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

					QSharedPointer<AL_IPXACTModels::View> view(
						new AL_IPXACTModels::View(QStringLiteral(VIEW_NAME_hierarchical)));
					QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> hierarchyInstantiation(
						new AL_IPXACTModels::DesignConfigurationInstantiation(
							prepared.designCfgVLNV.getName() + QStringLiteral("_") + prepared.designCfgVLNV.getVersion()));
					hierarchyInstantiation->setDesignConfigurationReference(
						QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
							new AL_IPXACTModels::ConfigurableVLNVReference(prepared.designCfgVLNV)));
					view->setDesignConfigurationInstantiationRef(hierarchyInstantiation->name());
					prepared.component->getViews()->append(view);
					prepared.component->getDesignConfigurationInstantiations()->append(hierarchyInstantiation);

					prepared.design = QSharedPointer<AL_IPXACTModels::Design>(
						new AL_IPXACTModels::Design(prepared.designVLNV));
					prepared.design->setDesignImplementation(AL_IPXACTModels::KactusAttribute::HW);
					prepared.design->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

					prepared.designConf = QSharedPointer<AL_IPXACTModels::DesignConfiguration>(
						new AL_IPXACTModels::DesignConfiguration(prepared.designCfgVLNV));
					prepared.designConf->setDesignRef(prepared.designVLNV);
					prepared.designConf->setDesignConfigImplementation(AL_IPXACTModels::KactusAttribute::HW);
					prepared.designConf->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());
					prepared.ok = true;
					return prepared;
				}

				//! Next free connection name. Added: 27.10.2026
				QString UniqueConnectionName(QString const& baseName, QSet<QString>& usedNames)
				{
					QString name = baseName.trimmed();
					if (name.isEmpty())
					{
						name = QStringLiteral("conn");
					}
					QString candidate = name;
					int suffix = 2;
					while (usedNames.contains(candidate))
					{
						candidate = name + QLatin1Char('_') + QString::number(suffix);
						++suffix;
					}
					usedNames.insert(candidate);
					return candidate;
				}

				//! New parameter id in the same uuid_ form as Parameter::createUuid(). Added: 02.11.2026
				QString NewParameterValueId()
				{
					QString formattedUuid = QUuid::createUuid().toString();
					formattedUuid.remove(QLatin1Char('{'));
					formattedUuid.remove(QLatin1Char('}'));
					formattedUuid.replace(QLatin1Char('-'), QLatin1Char('_'));
					formattedUuid.prepend(QStringLiteral("uuid_"));
					return formattedUuid;
				}

				//! Replace parameter-id tokens so a copied expression follows the wrapper id. Added: 02.11.2026
				QString ReplaceParameterIdTokens(
					QString const& expression,
					QMap<QString, QString> const& oldIdToNewId)
				{
					if (expression.isEmpty() || oldIdToNewId.isEmpty())
					{
						return expression;
					}

					// Same token split as ExpressionFormatter. Underscore stays inside a token,
					// so u_BIT_INTR_LSB is not rewritten when the old id is BIT_INTR_LSB.
					static QRegularExpression const nonAlpha(QStringLiteral("[^a-zA-Z0-9:_.]+"));
					QString result;
					int index = 0;
					QRegularExpressionMatchIterator matches = nonAlpha.globalMatch(expression);
					while (matches.hasNext())
					{
						QRegularExpressionMatch const match = matches.next();
						QString const token = expression.mid(index, match.capturedStart() - index);
						result += oldIdToNewId.value(token, token);
						result += match.captured();
						index = match.capturedEnd();
					}
					QString const tail = expression.mid(index);
					result += oldIdToNewId.value(tail, tail);
					return result;
				}

				// Changed: 04.11.2026 — Port map logical range, physical part select, and logical
				// tie-off follow the new wrapper parameter ids. isPresent retargeting stays.
				//! Point copied expressions at the new wrapper parameter ids. Added: 02.11.2026
				void RetargetWrapperParameterIds(
					QSharedPointer<AL_IPXACTModels::Component> const& component,
					QMap<QString, QString> const& oldIdToNewId)
				{
					if (component.isNull() || oldIdToNewId.isEmpty())
					{
						return;
					}

					auto retarget = [&oldIdToNewId](QString const& expression)
					{
						return ReplaceParameterIdTokens(expression, oldIdToNewId);
					};

					if (!component->getParameters().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *component->getParameters())
						{
							if (parameter.isNull())
							{
								continue;
							}
							QString const value = parameter->getValue();
							QString const retargetedValue = retarget(value);
							if (retargetedValue != value)
							{
								parameter->setValue(retargetedValue);
							}
							QString const arrayLeft = parameter->getArrayLeft();
							QString const retargetedArrayLeft = retarget(arrayLeft);
							if (retargetedArrayLeft != arrayLeft)
							{
								parameter->setArrayLeft(retargetedArrayLeft);
							}
							QString const arrayRight = parameter->getArrayRight();
							QString const retargetedArrayRight = retarget(arrayRight);
							if (retargetedArrayRight != arrayRight)
							{
								parameter->setArrayRight(retargetedArrayRight);
							}
						}
					}

					if (!component->getPorts().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Port> const& port : *component->getPorts())
						{
							if (port.isNull())
							{
								continue;
							}
							QString const leftBound = port->getLeftBound();
							QString const retargetedLeft = retarget(leftBound);
							if (retargetedLeft != leftBound)
							{
								port->setLeftBound(retargetedLeft);
							}
							QString const rightBound = port->getRightBound();
							QString const retargetedRight = retarget(rightBound);
							if (retargetedRight != rightBound)
							{
								port->setRightBound(retargetedRight);
							}
							QString const arrayLeft = port->getArrayLeft();
							QString const retargetedArrayLeft = retarget(arrayLeft);
							if (retargetedArrayLeft != arrayLeft)
							{
								port->setArrayLeft(retargetedArrayLeft);
							}
							QString const arrayRight = port->getArrayRight();
							QString const retargetedArrayRight = retarget(arrayRight);
							if (retargetedArrayRight != arrayRight)
							{
								port->setArrayRight(retargetedArrayRight);
							}
							QString const defaultValue = port->getDefaultValue();
							QString const retargetedDefault = retarget(defaultValue);
							if (retargetedDefault != defaultValue)
							{
								port->setDefaultValue(retargetedDefault);
							}
						}
					}

					if (!component->getBusInterfaces().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *component->getBusInterfaces())
						{
							if (bus.isNull())
							{
								continue;
							}
							QString const isPresent = bus->getIsPresent();
							QString const retargetedPresent = retarget(isPresent);
							if (retargetedPresent != isPresent)
							{
								bus->setIsPresent(retargetedPresent);
							}
							QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMaps =
								bus->getAllPortMaps();
							if (portMaps.isNull())
							{
								continue;
							}
							for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *portMaps)
							{
								if (portMap.isNull())
								{
									continue;
								}
								QString const portMapPresent = portMap->getIsPresent();
								QString const retargetedPortMapPresent = retarget(portMapPresent);
								if (retargetedPortMapPresent != portMapPresent)
								{
									portMap->setIsPresent(retargetedPortMapPresent);
								}

								// Changed: 04.11.2026 — A copied range such as BIT_INTR_LSB still named the
								// source id after that user-resolve parameter received a uuid_ id.
								QString const tieOff = portMap->getLogicalTieOff();
								QString const retargetedTieOff = retarget(tieOff);
								if (retargetedTieOff != tieOff)
								{
									portMap->setLogicalTieOff(retargetedTieOff);
								}

								QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> logicalPort =
									portMap->getLogicalPort();
								if (logicalPort && logicalPort->range_)
								{
									QString const rangeLeft = logicalPort->range_->getLeft();
									QString const retargetedRangeLeft = retarget(rangeLeft);
									if (retargetedRangeLeft != rangeLeft)
									{
										logicalPort->range_->setLeft(retargetedRangeLeft);
									}
									QString const rangeRight = logicalPort->range_->getRight();
									QString const retargetedRangeRight = retarget(rangeRight);
									if (retargetedRangeRight != rangeRight)
									{
										logicalPort->range_->setRight(retargetedRangeRight);
									}
								}

								QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> physicalPort =
									portMap->getPhysicalPort();
								if (physicalPort && physicalPort->partSelect_)
								{
									QString const partLeft = physicalPort->partSelect_->getLeftRange();
									QString const retargetedPartLeft = retarget(partLeft);
									if (retargetedPartLeft != partLeft)
									{
										physicalPort->partSelect_->setLeftRange(retargetedPartLeft);
									}
									QString const partRight = physicalPort->partSelect_->getRightRange();
									QString const retargetedPartRight = retarget(partRight);
									if (retargetedPartRight != partRight)
									{
										physicalPort->partSelect_->setRightRange(retargetedPartRight);
									}

									QSharedPointer<QStringList> indices = physicalPort->partSelect_->getIndices();
									if (indices)
									{
										for (int index = 0; index < indices->size(); ++index)
										{
											QString const indexExpression = indices->at(index);
											QString const retargetedIndex = retarget(indexExpression);
											if (retargetedIndex != indexExpression)
											{
												(*indices)[index] = retargetedIndex;
											}
										}
									}
								}
							}
						}
					}
				}

				//-----
				// Function: ApplyWrapperVerilogInstantiation()
				// Changed: 05.11.2026 — Do not copy the source file list. Add one file set
				// named fileSet. Its Verilog file and the instantiation module name are
				// library_componentName.v / library_componentName (subplat0 or subplat1).
				// Date: 05.11.2026
				// Register one component instantiation and point the hierarchical view at it.
				// No Verilog file is written to disk.
				//-----
				QString ApplyWrapperVerilogInstantiation(
					QSharedPointer<AL_IPXACTModels::Component> const& component)
				{
					if (component.isNull())
					{
						return QStringLiteral("Design Wrapper component is not available.");
					}
					if (component->getFileSets().isNull() || component->getViews().isNull()
						|| component->getComponentInstantiations().isNull())
					{
						return QStringLiteral("Design Wrapper documents are missing required lists.");
					}

					QString const moduleName = AL_Comm::Utils::DesignVerilogModuleName::ForLibrary(
						component->getVlnv().getLibrary(),
						component->getVlnv().getName());
					if (moduleName.isEmpty())
					{
						return QStringLiteral("Design Wrapper module name is empty.");
					}

					// New file set. The source component file list stays on that component. Added: 05.11.2026
					QString const fileSetName = QStringLiteral("fileSet");
					QSharedPointer<AL_IPXACTModels::FileSet> fileSet(
						new AL_IPXACTModels::FileSet(fileSetName));
					QSharedPointer<AL_IPXACTModels::File> verilogFile(
						new AL_IPXACTModels::File(
							moduleName + QStringLiteral(".v"),
							QStringLiteral("verilogSource")));
					fileSet->addFile(verilogFile);
					component->getFileSets()->append(fileSet);

					QSharedPointer<AL_IPXACTModels::ComponentInstantiation> instantiation(
						new AL_IPXACTModels::ComponentInstantiation(QStringLiteral("verilog_implementation")));
					instantiation->setLanguage(QStringLiteral("Verilog"));
					instantiation->setModuleName(moduleName);
					QSharedPointer<QStringList> fileSetRefs(new QStringList());
					fileSetRefs->append(fileSetName);
					instantiation->setFileSetReferences(fileSetRefs);
					component->getComponentInstantiations()->append(instantiation);

					QSharedPointer<AL_IPXACTModels::View> hierarchicalView;
					for (QSharedPointer<AL_IPXACTModels::View> const& view : *component->getViews())
					{
						if (view && view->name() == QStringLiteral(VIEW_NAME_hierarchical))
						{
							hierarchicalView = view;
							break;
						}
					}
					if (hierarchicalView.isNull())
					{
						return QStringLiteral("Design Wrapper hierarchical view is missing.");
					}

					hierarchicalView->setComponentInstantiationRef(instantiation->name());
					return QString();
				}

				//! Store Toggle Off-Page on one wrapper connection. Added: 27.10.2026
				void AddOffPageRoute(
					QSharedPointer<AL_IPXACTModels::Design> const& design,
					QString const& connectionName)
				{
					QSharedPointer<AL_IPXACTModels::ConnectionRoute> route(
						new AL_IPXACTModels::ConnectionRoute(connectionName));
					route->setOffpage(true);
					design->addRoute(route);
				}

				// Changed: 02.11.2026 — User-resolve parameters also fill instance configurable
				// element values with the copied u_ parameter id.
				// Changed: 27.10.2026 — Bus and ad-hoc wires store a ConnectionRoute with off-page set.
				//! Copy ports, buses, u_-prefixed parameters, one instance, and hierarchical wires. Added: 27.10.2026
				QString ApplyWrapperContent(
					QSharedPointer<AL_IPXACTModels::Component> const& component,
					QSharedPointer<AL_IPXACTModels::Design> const& design,
					QSharedPointer<AL_IPXACTModels::Component> const& source)
				{
					if (component.isNull() || design.isNull() || source.isNull())
					{
						return QStringLiteral("Design Wrapper source component is not available.");
					}
					if (component->getPorts().isNull() || component->getBusInterfaces().isNull()
						|| component->getParameters().isNull()
						|| design->getComponentInstances().isNull()
						|| design->getInterconnections().isNull()
						|| design->getAdHocConnections().isNull()
						|| design->getVendorExtensions().isNull())
					{
						return QStringLiteral("Design Wrapper documents are missing required lists.");
					}

					QMap<QString, QPointF> adHocPositions;
					int const ioX = 90;
					int ioY = AL_UI::GraphicsColumnConstants::MIN_Y_PLACEMENT;
					int const ioStep = AL_UI::GraphicsColumnConstants::IO_SPACING + 20;

					if (!source->getPorts().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Port> const& port : *source->getPorts())
						{
							if (port.isNull())
							{
								continue;
							}
							component->getPorts()->append(
								QSharedPointer<AL_IPXACTModels::Port>(new AL_IPXACTModels::Port(*port)));
						}
					}

					QSet<QString> busConnectionNames;
					if (!source->getBusInterfaces().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *source->getBusInterfaces())
						{
							if (bus.isNull())
							{
								continue;
							}
							component->getBusInterfaces()->append(
								QSharedPointer<AL_IPXACTModels::BusInterface>(
									new AL_IPXACTModels::BusInterface(*bus)));

							QSharedPointer<AL_IPXACTModels::InterfaceGraphicsData> graphics(
								new AL_IPXACTModels::InterfaceGraphicsData(bus->name(), QPointF(ioX, ioY)));
							graphics->setDirection(QVector2D(1, 0));
							design->getVendorExtensions()->append(graphics);
							ioY += ioStep;
						}
					}

					QSet<QString> parameterNames;
					// Source value id paired with the copied wrapper parameter for user resolve. Added: 02.11.2026
					QList<QPair<QString, QSharedPointer<AL_IPXACTModels::Parameter>>> userParameterBindings;
					// Source id to the new wrapper id. The instance keeps the source id. Added: 02.11.2026
					QMap<QString, QString> wrapperParameterIds;
					// Source parameterId values. A copied name is not remapped when it is one of these. Added: 04.11.2026
					QSet<QString> sourceParameterIds;
					if (!source->getParameters().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *source->getParameters())
						{
							if (parameter && !parameter->getValueId().isEmpty())
							{
								sourceParameterIds.insert(parameter->getValueId());
							}
						}

						for (QSharedPointer<AL_IPXACTModels::Parameter> const& parameter : *source->getParameters())
						{
							if (parameter.isNull())
							{
								continue;
							}
							QString const prefixedName = QStringLiteral("u_") + parameter->name();
							if (parameterNames.contains(prefixedName))
							{
								return QStringLiteral("Parameter names collide after the u_ prefix: %1")
									.arg(prefixedName);
							}
							parameterNames.insert(prefixedName);
							QSharedPointer<AL_IPXACTModels::Parameter> copy(
								new AL_IPXACTModels::Parameter(*parameter));
							copy->setName(prefixedName);
							component->getParameters()->append(copy);
							// Changed: 04.11.2026 — Also map the source name, such as IP_ID in "IP_ID == 0",
							// onto the new wrapper id. Skip a name that is already a source parameterId.
							// Changed: 02.11.2026 — A shared id makes f(x) show the instance name
							// BIT_INTR_LSB / IP_ID. A new id resolves to u_BIT_INTR_LSB / u_IP_ID.
							// Changed: 02.11.2026 — Keep user-resolve parameters so the instance
							// configurable element can reference the copied u_ parameter id.
							if (parameter->getValueResolve().compare(QStringLiteral("user"), Qt::CaseInsensitive) == 0
								&& !parameter->getValueId().isEmpty())
							{
								QString const sourceValueId = parameter->getValueId();
								// Changed: 02.11.2026 — createUuid() is private. setValueId() uses the same uuid_ form.
								copy->setValueId(NewParameterValueId());
								wrapperParameterIds.insert(sourceValueId, copy->getValueId());
								QString const sourceName = parameter->name();
								if (!sourceName.isEmpty() && !sourceParameterIds.contains(sourceName))
								{
									wrapperParameterIds.insert(sourceName, copy->getValueId());
								}
								userParameterBindings.append(qMakePair(sourceValueId, copy));
							}
						}
					}
					// Changed: 02.11.2026 — Copied port and parameter expressions follow the new u_ ids.
					RetargetWrapperParameterIds(component, wrapperParameterIds);

					QString const instanceName = QStringLiteral("u_") + source->getVlnv().getName();
					QSharedPointer<AL_IPXACTModels::ComponentInstance> instance(
						new AL_IPXACTModels::ComponentInstance(
							instanceName,
							QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
								new AL_IPXACTModels::ConfigurableVLNVReference(source->getVlnv()))));
					instance->setPosition(QPointF(
						AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH + 40,
						AL_UI::GraphicsColumnConstants::MIN_Y_PLACEMENT));
					design->getComponentInstances()->append(instance);

					// Changed: 02.11.2026 — referenceId is the source id. The value is the new u_ parameter id.
					// Changed: 02.11.2026 — Bind each user-resolve parameter to its u_ copy.
					// referenceId is the source id; the value is the wrapper parameter id.
					if (instance->getConfigurableElementValues().isNull())
					{
						return QStringLiteral("Design Wrapper instance is missing configurable element values.");
					}
					for (QPair<QString, QSharedPointer<AL_IPXACTModels::Parameter>> const& binding : userParameterBindings)
					{
						if (binding.second.isNull())
						{
							continue;
						}
						// Wrapper parameter id stored in the configurable element expression. Added: 02.11.2026
						QString const wrapperValueId = binding.second->getValueId();
						if (wrapperValueId.isEmpty())
						{
							continue;
						}
						instance->getConfigurableElementValues()->append(
							QSharedPointer<AL_IPXACTModels::ConfigurableElementValue>(
								new AL_IPXACTModels::ConfigurableElementValue(
									wrapperValueId, binding.first)));
						binding.second->increaseUsageCount();
					}

					if (!source->getBusInterfaces().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *source->getBusInterfaces())
						{
							if (bus.isNull())
							{
								continue;
							}
							QString const connectionName = UniqueConnectionName(bus->name(), busConnectionNames);
							QSharedPointer<AL_IPXACTModels::Interconnection> interconnection(
								new AL_IPXACTModels::Interconnection(
									connectionName,
									QSharedPointer<AL_IPXACTModels::ActiveInterface>(
										new AL_IPXACTModels::ActiveInterface(instanceName, bus->name()))));
							interconnection->getHierInterfaces()->append(
								QSharedPointer<AL_IPXACTModels::HierInterface>(
									new AL_IPXACTModels::HierInterface(bus->name())));
							design->getInterconnections()->append(interconnection);
							// Changed: 27.10.2026 — Same ConnectionRoute off-page flag as Toggle Off-Page.
							AddOffPageRoute(design, connectionName);
						}
					}

					QSet<QString> adHocNames;
					if (!source->getPorts().isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::Port> const& port : *source->getPorts())
						{
							if (port.isNull() || !port->isAdHocVisible())
							{
								continue;
							}
							QString const connectionName = UniqueConnectionName(port->name(), adHocNames);
							QSharedPointer<AL_IPXACTModels::AdHocConnection> adHoc(
								new AL_IPXACTModels::AdHocConnection(connectionName));
							adHoc->getExternalPortReferences()->append(
								QSharedPointer<AL_IPXACTModels::PortReference>(
									new AL_IPXACTModels::PortReference(port->name())));
							adHoc->getInternalPortReferences()->append(
								QSharedPointer<AL_IPXACTModels::PortReference>(
									new AL_IPXACTModels::PortReference(port->name(), instanceName)));
							design->getAdHocConnections()->append(adHoc);
							// Changed: 27.10.2026 — Same ConnectionRoute off-page flag as Toggle Off-Page.
							AddOffPageRoute(design, connectionName);
							adHocPositions.insert(port->name(), QPointF(ioX, ioY));
							ioY += ioStep;
						}
					}

					if (!adHocPositions.isEmpty())
					{
						design->setAdHocPortPositions(adHocPositions);
					}
					return QString();
				}

				//! Write Component, Design, and DesignCfg. Added: 27.10.2026
				bool WriteDesignDocuments(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& handler,
					QString const& designPath,
					QSharedPointer<AL_IPXACTModels::Component> const& component,
					QSharedPointer<AL_IPXACTModels::Design> const& design,
					QSharedPointer<AL_IPXACTModels::DesignConfiguration> const& designConf,
					QString& errorMessage)
				{
					handler->beginSave();
					bool success = true;
					if (!handler->writeModelToFile(designPath, component))
					{
						success = false;
					}
					if (!handler->writeModelToFile(designPath, design))
					{
						success = false;
					}
					if (!handler->writeModelToFile(designPath, designConf))
					{
						success = false;
					}
					handler->endSave();
					if (!success)
					{
						errorMessage = QStringLiteral("Error saving design to disk.");
					}
					return success;
				}
			} // namespace

			//-----
			// Function: NewDesign::NewDesign()
			// Date: 17.09.2026
			// Bind ProjectDesignHandler for New Design create.
			//-----
			NewDesign::NewDesign(QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
				: _ProjectDesignHandler(projectDesignHandler)
			{
			}

			//-----
			// Function: NewDesign::Create()
			// Changed: 22.10.2026 — Library check uses Create::NormalizeLibrary and
			// Create::Message so subplat0 and subplat1 stay on the shared allow-list.
			// Date: 17.09.2026
			// Create Component + Design + DesignCfg (from former CreateDesign::ServiceRun).
			//-----
			AL_Interface::NewDesignResult NewDesign::Create(
				VLNV const& componentVlnv,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::NewDesignResult result;
				int const total = 4;
				int done = 0;

				ReportProgress(progress, ++done, total, QStringLiteral("Validating VLNV..."));

				if (_ProjectDesignHandler.isNull())
				{
					result.errorMessage = QStringLiteral("Project design handler is not available.");
					return result;
				}

				VLNV inputVlnv = componentVlnv;

				// Changed: 22.10.2026 — Empty when the library is not system, chip,
				// platform, subplat0, or subplat1. NormalizeLibrary lowercases the stored name.
				QString const libraryName =
					AL_Comm::Validation::Design::Create::NormalizeLibrary(inputVlnv.getLibrary());
				if (libraryName.isEmpty())
				{
					result.errorMessage = AL_Comm::Validation::Design::Create::Message(
						AL_Comm::Validation::Design::CreateError::LibraryNotAllowed);
					return result;
				}

				if (inputVlnv.getVendor().trimmed().isEmpty()
					|| inputVlnv.getName().trimmed().isEmpty()
					|| inputVlnv.getVersion().trimmed().isEmpty())
				{
					result.errorMessage = QStringLiteral("Vendor, name, and version must not be empty.");
					return result;
				}

				QString baseName = inputVlnv.getName().trimmed();
				if (baseName.endsWith(QStringLiteral(".designcfg")))
				{
					baseName.chop(QStringLiteral(".designcfg").size());
				}
				else if (baseName.endsWith(QStringLiteral(".design")))
				{
					baseName.chop(QStringLiteral(".design").size());
				}

				VLNV componentVLNV(
					VLNV::COMPONENT,
					inputVlnv.getVendor(),
					libraryName,
					baseName,
					inputVlnv.getVersion());
				VLNV designVLNV(
					VLNV::DESIGN,
					inputVlnv.getVendor(),
					libraryName,
					baseName + QStringLiteral(".design"),
					inputVlnv.getVersion());
				VLNV designCfgVLNV(
					VLNV::DESIGNCONFIGURATION,
					inputVlnv.getVendor(),
					libraryName,
					baseName + QStringLiteral(".designcfg"),
					inputVlnv.getVersion());

				if (_ProjectDesignHandler->contains(componentVLNV)
					|| _ProjectDesignHandler->contains(designVLNV)
					|| _ProjectDesignHandler->contains(designCfgVLNV))
				{
					result.errorMessage = QStringLiteral(
						"Target VLNV already exists. component/design/designcfg must be new.");
					return result;
				}

				QString designPath =
					AwmProperties::Inst()->Project_Default_awm()->designs_vlnv(componentVLNV);
				if (designPath.trimmed().isEmpty())
				{
					result.errorMessage = QStringLiteral("Current project path is empty.");
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("Building documents..."));

				QSharedPointer<AL_IPXACTModels::Component> component(
					new AL_IPXACTModels::Component(componentVLNV));
				component->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

				QSharedPointer<AL_IPXACTModels::View> view(
					new AL_IPXACTModels::View(QStringLiteral(VIEW_NAME_hierarchical)));
				QSharedPointer<AL_IPXACTModels::DesignConfigurationInstantiation> hierarchyInstantiation(
					new AL_IPXACTModels::DesignConfigurationInstantiation(
						designCfgVLNV.getName() + QStringLiteral("_") + designCfgVLNV.getVersion()));
				hierarchyInstantiation->setDesignConfigurationReference(
					QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference>(
						new AL_IPXACTModels::ConfigurableVLNVReference(designCfgVLNV)));
				view->setDesignConfigurationInstantiationRef(hierarchyInstantiation->name());
				component->getViews()->append(view);
				component->getDesignConfigurationInstantiations()->append(hierarchyInstantiation);

				QSharedPointer<AL_IPXACTModels::Design> newDesign(
					new AL_IPXACTModels::Design(designVLNV));
				newDesign->setDesignImplementation(AL_IPXACTModels::KactusAttribute::HW);
				newDesign->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());
				newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(
					new AL_IPXACTModels::ColumnDesc(
						QStringLiteral("IO"),
						AL_IPXACTModels::ColumnTypes::IO,
						0,
						AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH)));
				newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(
					new AL_IPXACTModels::ColumnDesc(
						QStringLiteral("Buses"),
						AL_IPXACTModels::ColumnTypes::BUSES,
						0,
						AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));
				newDesign->addColumn(QSharedPointer<AL_IPXACTModels::ColumnDesc>(
					new AL_IPXACTModels::ColumnDesc(
						QStringLiteral("Components"),
						AL_IPXACTModels::ColumnTypes::COMPONENTS,
						0,
						AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH)));

				QSharedPointer<AL_IPXACTModels::DesignConfiguration> designConf(
					new AL_IPXACTModels::DesignConfiguration(designCfgVLNV));
				designConf->setDesignRef(designVLNV);
				designConf->setDesignConfigImplementation(AL_IPXACTModels::KactusAttribute::HW);
				designConf->setVersion(AL_KactusAPI::VersionHelper::versionFileStr());

				ReportProgress(progress, ++done, total, QStringLiteral("Writing files..."));

				_ProjectDesignHandler->beginSave();
				bool success = true;
				if (!_ProjectDesignHandler->writeModelToFile(designPath, component))
				{
					success = false;
				}
				if (!_ProjectDesignHandler->writeModelToFile(designPath, newDesign))
				{
					success = false;
				}
				if (!_ProjectDesignHandler->writeModelToFile(designPath, designConf))
				{
					success = false;
				}
				_ProjectDesignHandler->endSave();

				if (!success)
				{
					result.errorMessage = QStringLiteral("Error saving design to disk.");
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("New Design completed"));
				result.success = true;
				result.componentVlnv = componentVLNV;
				return result;
			}

			//-----
			// Function: NewDesign::CreateWrapper()
			// Changed: 05.11.2026 — Register a new file set named fileSet. The Verilog
			// file and module name are library_componentName, not the source file list.
			// Changed: 05.11.2026 — Copy source Verilog file sets and a component
			// instantiation, and point the hierarchical view at that instantiation.
			// Date: 27.10.2026
			// Same Component + Design + DesignCfg write as Create, then wrap one
			// Project Library Component (ports, buses, u_ parameters, instance, wires).
			//-----
			AL_Interface::NewDesignResult NewDesign::CreateWrapper(
				VLNV const& componentVlnv,
				QSharedPointer<AL_IPXACTModels::Component> sourceComponent,
				std::function<void(int done, int total, QString const& status)> progress)
			{
				AL_Interface::NewDesignResult result;
				int const total = 4;
				int done = 0;

				ReportProgress(progress, ++done, total, QStringLiteral("Validating VLNV..."));

				PreparedDesignDocuments prepared = PrepareDesignDocuments(
					_ProjectDesignHandler, componentVlnv, true);
				if (!prepared.ok)
				{
					result.errorMessage = prepared.errorMessage;
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("Building documents..."));

				QSharedPointer<AL_IPXACTModels::ColumnDesc> ioColumn(
					new AL_IPXACTModels::ColumnDesc(
						QStringLiteral("IO"),
						AL_IPXACTModels::ColumnTypes::IO,
						0,
						AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH));
				ioColumn->setPosition(0);
				prepared.design->addColumn(ioColumn);

				QSharedPointer<AL_IPXACTModels::ColumnDesc> componentColumn(
					new AL_IPXACTModels::ColumnDesc(
						QStringLiteral("Component"),
						AL_IPXACTModels::ColumnTypes::COMPONENTS,
						0,
						AL_UI::GraphicsColumnConstants::COMPONENT_COLUMN_WIDTH));
				componentColumn->setPosition(
					static_cast<unsigned int>(AL_UI::GraphicsColumnConstants::IO_COLUMN_WIDTH));
				prepared.design->addColumn(componentColumn);

				QString const populateError = ApplyWrapperContent(
					prepared.component, prepared.design, sourceComponent);
				if (!populateError.isEmpty())
				{
					result.errorMessage = populateError;
					return result;
				}

				// Changed: 05.11.2026 — Register fileSet / library_componentName.v on the
				// wrapper component. The source component file list is not copied.
				QString const verilogError = ApplyWrapperVerilogInstantiation(prepared.component);
				if (!verilogError.isEmpty())
				{
					result.errorMessage = verilogError;
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("Writing files..."));

				if (!WriteDesignDocuments(
					_ProjectDesignHandler,
					prepared.designPath,
					prepared.component,
					prepared.design,
					prepared.designConf,
					result.errorMessage))
				{
					return result;
				}

				ReportProgress(progress, ++done, total, QStringLiteral("Design Wrapper completed"));
				result.success = true;
				result.componentVlnv = prepared.componentVLNV;
				return result;
			}
		}
	}
}
