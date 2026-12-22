#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignBase.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		namespace
		{
			namespace Local
			{
				//-----
				// Function: Local::SetError()
				// Date: 16.12.2026
				// Writes the English failure text when the caller passed an error pointer.
				//-----
				void SetError(QString* error, QString const& text)
				{
					if (error != nullptr)
					{
						*error = text;
					}
				}

				//-----
				// Function: Local::SameBusDefinition()
				// Date: 16.12.2026
				// Compares vendor, library, name, and version. The IP-XACT type is ignored.
				//-----
				bool SameBusDefinition(VLNV const& busType, VLNV const& busIfVlnv)
				{
					return busType.getVendor() == busIfVlnv.getVendor()
						&& busType.getLibrary() == busIfVlnv.getLibrary()
						&& busType.getName() == busIfVlnv.getName()
						&& busType.getVersion() == busIfVlnv.getVersion();
				}

				//-----
				// Function: Local::InterfaceModeOf()
				// Date: 16.12.2026
				// Maps master, slave, system, or all. Mirrored modes are not accepted here.
				//-----
				bool InterfaceModeOf(QString const& text, General::InterfaceMode& mode, bool& matchAll)
				{
					QString const value = text.trimmed();
					if (value.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0)
					{
						matchAll = true;
						return true;
					}

					matchAll = false;
					if (value.compare(QStringLiteral("master"), Qt::CaseInsensitive) == 0)
					{
						mode = General::MASTER;
						return true;
					}

					if (value.compare(QStringLiteral("slave"), Qt::CaseInsensitive) == 0)
					{
						mode = General::SLAVE;
						return true;
					}

					if (value.compare(QStringLiteral("system"), Qt::CaseInsensitive) == 0)
					{
						mode = General::SYSTEM;
						return true;
					}

					return false;
				}

				//-----
				// Function: Local::DirectionOf()
				// Changed: 16.12.2026 — Qualify DirectionTypes as AL_IPXACTModels::DirectionTypes.
				// Date: 16.12.2026
				// Maps in, out, inout, or all onto a physical port direction.
				//-----
				bool DirectionOf(QString const& text, AL_IPXACTModels::DirectionTypes::Direction& direction, bool& matchAll)
				{
					QString const value = text.trimmed();
					if (value.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0)
					{
						matchAll = true;
						return true;
					}

					matchAll = false;
					if (value.compare(QStringLiteral("in"), Qt::CaseInsensitive) == 0)
					{
						direction = AL_IPXACTModels::DirectionTypes::IN;
						return true;
					}

					if (value.compare(QStringLiteral("out"), Qt::CaseInsensitive) == 0)
					{
						direction = AL_IPXACTModels::DirectionTypes::OUT;
						return true;
					}

					if (value.compare(QStringLiteral("inout"), Qt::CaseInsensitive) == 0)
					{
						direction = AL_IPXACTModels::DirectionTypes::INOUT;
						return true;
					}

					return false;
				}

				//-----
				// Function: Local::DirectionMatches()
				// Date: 16.12.2026
				// all keeps the name. A chosen direction drops a missing, phantom, or different port.
				//-----
				bool DirectionMatches(
					QSharedPointer<AL_IPXACTModels::Component const> const& component,
					QString const& portName,
					bool matchAll,
					AL_IPXACTModels::DirectionTypes::Direction direction)
				{
					if (matchAll)
					{
						return true;
					}

					QSharedPointer<AL_IPXACTModels::Port> const port = component->getPort(portName);
					return !port.isNull() && port->getDirection() == direction;
				}

				//-----
				// Function: Local::ModelOf()
				// Date: 16.12.2026
				// Read a document from the design cache, then the project library.
				// getDesign() is not used because a miss opens an error dialog.
				//-----
				QSharedPointer<AL_IPXACTModels::Document const> ModelOf(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					VLNV const& vlnv)
				{
					if (!vlnv.isValid())
					{
						return QSharedPointer<AL_IPXACTModels::Document const>();
					}

					if (!designHandler.isNull() && designHandler->containsInDesignCache(vlnv))
					{
						return designHandler->getModelReadOnly(vlnv);
					}

					if (!projectLibraryHandler.isNull() && projectLibraryHandler->contains(vlnv))
					{
						return projectLibraryHandler->getModel(vlnv);
					}

					return QSharedPointer<AL_IPXACTModels::Document const>();
				}

				//-----
				// Function: Local::DesignOf()
				// Date: 16.12.2026
				// Resolve a view hierRef that is a design or a design configuration.
				//-----
				QSharedPointer<AL_IPXACTModels::Design const> DesignOf(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					VLNV const& hierRef)
				{
					QSharedPointer<AL_IPXACTModels::Document const> const document =
						ModelOf(designHandler, projectLibraryHandler, hierRef);
					QSharedPointer<AL_IPXACTModels::DesignConfiguration const> const configuration =
						document.dynamicCast<AL_IPXACTModels::DesignConfiguration const>();
					if (!configuration.isNull())
					{
						return ModelOf(designHandler, projectLibraryHandler, configuration->getDesignRef())
							.dynamicCast<AL_IPXACTModels::Design const>();
					}

					return document.dynamicCast<AL_IPXACTModels::Design const>();
				}

				//-----
				// Function: Local::SameComponentVlnv()
				// Date: 16.12.2026
				// Compares vendor, library, name, and version. The IP-XACT type is ignored.
				//-----
				bool SameComponentVlnv(VLNV const& componentRef, VLNV const& componentVlnv)
				{
					return componentRef.getVendor() == componentVlnv.getVendor()
						&& componentRef.getLibrary() == componentVlnv.getLibrary()
						&& componentRef.getName() == componentVlnv.getName()
						&& componentRef.getVersion() == componentVlnv.getVersion();
				}

				//-----
				// Function: Local::CollectInstancePaths()
				// Date: 16.12.2026
				// Walk one design in document order. A design already on this path is skipped.
				//-----
				void CollectInstancePaths(
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& designHandler,
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_IPXACTModels::Design const> const& design,
					QString const& instanceHier,
					VLNV const& componentVlnv,
					QSet<QString>& pathDesigns,
					QStringList& paths)
				{
					if (design.isNull())
					{
						return;
					}

					QString const designKey = design->getVlnv().toString();
					bool const tracked = !designKey.isEmpty();
					if (tracked && pathDesigns.contains(designKey))
					{
						return;
					}

					if (tracked)
					{
						pathDesigns.insert(designKey);
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> const instances =
						design->getComponentInstances();
					if (!instances.isNull())
					{
						for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
						{
							if (instance.isNull()
								|| instance->getInstanceName().isEmpty()
								|| instance->getComponentRef().isNull())
							{
								continue;
							}

							QString const childHier = instanceHier.isEmpty()
								? instance->getInstanceName()
								: instanceHier + QLatin1Char('/') + instance->getInstanceName();
							if (SameComponentVlnv(*instance->getComponentRef(), componentVlnv))
							{
								paths.append(childHier);
							}

							QSharedPointer<AL_IPXACTModels::Component const> const child =
								ModelOf(designHandler, projectLibraryHandler, *instance->getComponentRef())
									.dynamicCast<AL_IPXACTModels::Component const>();
							if (child.isNull() || child->getHierViews().isEmpty())
							{
								continue;
							}

							CollectInstancePaths(
								designHandler,
								projectLibraryHandler,
								DesignOf(
									designHandler,
									projectLibraryHandler,
									child->getHierRef(child->getHierViews().first())),
								childHier,
								componentVlnv,
								pathDesigns,
								paths);
						}
					}

					if (tracked)
					{
						pathDesigns.remove(designKey);
					}
				}
			}
		}

		//-----
		// Function: DesignBase::DesignBase()
		// Date: 16.12.2026
		// Stores the handlers used by GetBusInterfacePhysicalPortNames().
		//-----
		DesignBase::DesignBase(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: _ProjectDesignHandler(projectDesignHandler)
			, _ProjectLibraryHandler(projectLibraryHandler)
		{
		}

		//-----
		// Function: DesignBase::~DesignBase()
		// Date: 16.12.2026
		// Out-of-line pure virtual destructor. Derived types can be deleted through DesignBase.
		//-----
		DesignBase::~DesignBase() = default;

		//-----
		// Function: DesignBase::GetBusInterfacePhysicalPortNames()
		// Changed: 16.12.2026 — Keep buses of interfaceMode and physical ports of direction.
		// Date: 16.12.2026
		// Open the view design, find the instance, and list physical ports of matching buses.
		//-----
		QStringList DesignBase::GetBusInterfacePhysicalPortNames(
			VLNV const& designVlnv,
			QString const& viewName,
			QString const& instanceName,
			VLNV const& busIfVlnv,
			QString const& interfaceMode,
			QString const& direction,
			QString* error) const
		{
			if (error != nullptr)
			{
				error->clear();
			}

			if (!designVlnv.isValid())
			{
				Local::SetError(error, QStringLiteral("Component VLNV is not valid."));
				return QStringList();
			}

			if (viewName.trimmed().isEmpty())
			{
				Local::SetError(error, QStringLiteral("View name is empty."));
				return QStringList();
			}

			if (instanceName.trimmed().isEmpty())
			{
				Local::SetError(error, QStringLiteral("Component instance name is empty."));
				return QStringList();
			}

			if (!busIfVlnv.isValid())
			{
				Local::SetError(error, QStringLiteral("Bus interface VLNV is not valid."));
				return QStringList();
			}

			// Changed: 16.12.2026 — Reject a mode or direction outside master/slave/system and in/out/inout/all.
			General::InterfaceMode selectedMode = General::INTERFACE_MODE_COUNT;
			bool matchAllModes = false;
			if (!Local::InterfaceModeOf(interfaceMode, selectedMode, matchAllModes))
			{
				Local::SetError(error, QStringLiteral("Mode must be master, slave, system, or all."));
				return QStringList();
			}

			AL_IPXACTModels::DirectionTypes::Direction selectedDirection = AL_IPXACTModels::DirectionTypes::DIRECTION_INVALID;
			bool matchAllDirections = false;
			if (!Local::DirectionOf(direction, selectedDirection, matchAllDirections))
			{
				Local::SetError(error, QStringLiteral("Direction must be in, out, inout, or all."));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::Component const> const owner =
				Local::ModelOf(_ProjectDesignHandler, _ProjectLibraryHandler, designVlnv)
					.dynamicCast<AL_IPXACTModels::Component const>();
			if (owner.isNull())
			{
				Local::SetError(
					error,
					QStringLiteral("Component was not found.\n%1").arg(designVlnv.toString()));
				return QStringList();
			}

			if (!owner->getViewNames().contains(viewName))
			{
				Local::SetError(
					error,
					QStringLiteral("View is not in the component.\n%1").arg(viewName));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::Design const> const design = Local::DesignOf(
				_ProjectDesignHandler,
				_ProjectLibraryHandler,
				owner->getHierRef(viewName));
			if (design.isNull())
			{
				Local::SetError(
					error,
					QStringLiteral("The selected view has no design.\n%1").arg(viewName));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> componentRef;
			QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::ComponentInstance>>> const instances =
				design->getComponentInstances();
			if (!instances.isNull())
			{
				for (QSharedPointer<AL_IPXACTModels::ComponentInstance> const& instance : *instances)
				{
					if (instance.isNull() || instance->getInstanceName() != instanceName)
					{
						continue;
					}

					componentRef = instance->getComponentRef();
					break;
				}
			}

			if (componentRef.isNull() || !componentRef->isValid())
			{
				Local::SetError(
					error,
					QStringLiteral("Component instance was not found.\n%1").arg(instanceName));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::Component const> const instanceComponent =
				Local::ModelOf(_ProjectDesignHandler, _ProjectLibraryHandler, *componentRef)
					.dynamicCast<AL_IPXACTModels::Component const>();
			if (instanceComponent.isNull())
			{
				Local::SetError(
					error,
					QStringLiteral("Component was not found.\n%1").arg(componentRef->toString()));
				return QStringList();
			}

			QStringList lines;
			QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>> const buses =
				instanceComponent->getBusInterfaces();
			if (buses.isNull())
			{
				return lines;
			}

			for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *buses)
			{
				if (bus.isNull() || !Local::SameBusDefinition(bus->getBusType(), busIfVlnv))
				{
					continue;
				}

				// Changed: 16.12.2026 — A chosen mode keeps only that interface mode.
				if (!matchAllModes && bus->getInterfaceMode() != selectedMode)
				{
					continue;
				}

				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> const portMaps =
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

					QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const physicalPort =
						portMap->getPhysicalPort();
					if (physicalPort.isNull() || physicalPort->name_.isEmpty())
					{
						continue;
					}

					// Changed: 16.12.2026 — A chosen direction keeps only that physical port direction.
					if (!Local::DirectionMatches(
						instanceComponent,
						physicalPort->name_,
						matchAllDirections,
						selectedDirection))
					{
						continue;
					}

					lines.append(bus->name() + QLatin1Char(' ') + physicalPort->name_);
				}
			}

			return lines;
		}

		//-----
		// Function: DesignBase::GetComponentInstancePaths()
		// Date: 16.12.2026
		// Open the first hierarchical view and collect matching instance paths.
		//-----
		QStringList DesignBase::GetComponentInstancePaths(
			VLNV const& designRootVlnv,
			VLNV const& componentVlnv,
			QString* error) const
		{
			if (error != nullptr)
			{
				error->clear();
			}

			if (!designRootVlnv.isValid())
			{
				Local::SetError(error, QStringLiteral("Design root VLNV is not valid."));
				return QStringList();
			}

			if (!componentVlnv.isValid())
			{
				Local::SetError(error, QStringLiteral("Component VLNV is not valid."));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::Component const> const owner =
				Local::ModelOf(_ProjectDesignHandler, _ProjectLibraryHandler, designRootVlnv)
					.dynamicCast<AL_IPXACTModels::Component const>();
			if (owner.isNull())
			{
				Local::SetError(
					error,
					QStringLiteral("Component was not found.\n%1").arg(designRootVlnv.toString()));
				return QStringList();
			}

			if (owner->getHierViews().isEmpty())
			{
				Local::SetError(
					error,
					QStringLiteral("The component has no design.\n%1").arg(designRootVlnv.toString()));
				return QStringList();
			}

			QSharedPointer<AL_IPXACTModels::Design const> const design = Local::DesignOf(
				_ProjectDesignHandler,
				_ProjectLibraryHandler,
				owner->getHierRef(owner->getHierViews().first()));
			if (design.isNull())
			{
				Local::SetError(
					error,
					QStringLiteral("The component has no design.\n%1").arg(designRootVlnv.toString()));
				return QStringList();
			}

			QStringList paths;
			QSet<QString> pathDesigns;
			Local::CollectInstancePaths(
				_ProjectDesignHandler,
				_ProjectLibraryHandler,
				design,
				QString(),
				componentVlnv,
				pathDesigns,
				paths);
			return paths;
		}
	}
}
