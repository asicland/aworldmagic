#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/CurDesign/TopIO.h>

namespace AL_Behavior
{
	namespace CurDesign
	{
		namespace
		{
			namespace Local
			{
				//-----
				// Function: Local::LoadComponent()
				// Date: 17.12.2026
				// Open the design component from the project library, then the design handler.
				//-----
				QSharedPointer<AL_IPXACTModels::Component> LoadComponent(
					QSharedPointer<AL_AwmApi::ProjectLibraryHandler> const& projectLibraryHandler,
					QSharedPointer<AL_KactusAPI::ProjectDesignHandler> const& projectDesignHandler,
					VLNV const& componentVlnv)
				{
					if (!componentVlnv.isValid())
					{
						return QSharedPointer<AL_IPXACTModels::Component>();
					}

					if (!projectLibraryHandler.isNull())
					{
						QSharedPointer<AL_IPXACTModels::Component> const component =
							projectLibraryHandler->getModel(componentVlnv)
								.dynamicCast<AL_IPXACTModels::Component>();
						if (!component.isNull())
						{
							return component;
						}
					}

					if (projectDesignHandler.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::Component>();
					}

					return projectDesignHandler->getModel(componentVlnv)
						.dynamicCast<AL_IPXACTModels::Component>();
				}

				//-----
				// Function: Local::FindBusInterface()
				// Date: 17.12.2026
				// Find a component bus interface by name without case.
				//-----
				QSharedPointer<AL_IPXACTModels::BusInterface> FindBusInterface(
					QSharedPointer<AL_IPXACTModels::Component> const& component,
					QString const& busName)
				{
					if (component.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::BusInterface>();
					}

					QSharedPointer<AL_IPXACTModels::BusInterface> const exact =
						component->getBusInterface(busName);
					if (!exact.isNull())
					{
						return exact;
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::BusInterface>>> const buses =
						component->getBusInterfaces();
					if (buses.isNull())
					{
						return QSharedPointer<AL_IPXACTModels::BusInterface>();
					}

					for (QSharedPointer<AL_IPXACTModels::BusInterface> const& bus : *buses)
					{
						if (!bus.isNull() && bus->name().compare(busName, Qt::CaseInsensitive) == 0)
						{
							return bus;
						}
					}

					return QSharedPointer<AL_IPXACTModels::BusInterface>();
				}

				//-----
				// Function: Local::PortMapLine()
				// Date: 17.12.2026
				// Format one port map as logical plus physical, tie-off, or unmapped.
				//-----
				QString PortMapLine(QSharedPointer<AL_IPXACTModels::PortMap> const& portMap)
				{
					QString logicalName;
					QSharedPointer<AL_IPXACTModels::PortMap::LogicalPort> const logicalPort =
						portMap->getLogicalPort();
					if (!logicalPort.isNull())
					{
						logicalName = logicalPort->name_;
					}

					QString physicalName;
					QSharedPointer<AL_IPXACTModels::PortMap::PhysicalPort> const physicalPort =
						portMap->getPhysicalPort();
					if (!physicalPort.isNull())
					{
						physicalName = physicalPort->name_;
					}

					if (!physicalName.isEmpty())
					{
						return QStringLiteral("logical=%1 physical=%2").arg(logicalName, physicalName);
					}

					QString const tieOff = portMap->getLogicalTieOff();
					if (!tieOff.isEmpty())
					{
						return QStringLiteral("logical=%1 tieoff=%2").arg(logicalName, tieOff);
					}

					return QStringLiteral("logical=%1 (unmapped)").arg(logicalName);
				}

				//-----
				// Function: Local::PortMapLines()
				// Date: 17.12.2026
				// Collect every port map line of one bus interface.
				//-----
				QStringList PortMapLines(QSharedPointer<AL_IPXACTModels::BusInterface> const& busInterface)
				{
					QStringList lines;
					if (busInterface.isNull())
					{
						return lines;
					}

					QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> const portMaps =
						busInterface->getAllPortMaps();
					if (portMaps.isNull())
					{
						return lines;
					}

					for (QSharedPointer<AL_IPXACTModels::PortMap> const& portMap : *portMaps)
					{
						if (portMap.isNull())
						{
							continue;
						}

						lines.append(PortMapLine(portMap));
					}

					return lines;
				}
			}
		}

		//-----
		// Function: TopIO::TopIO()
		// Date: 17.12.2026
		// Stores the handlers. Factory is the only caller.
		//-----
		TopIO::TopIO(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: Base(projectDesignHandler, projectLibraryHandler)
		{
		}

		//-----
		// Function: TopIO::Query()
		// Date: 17.12.2026
		// Opens the design, then reads one bus interface of its component.
		//-----
		TopIO::QueryResult TopIO::Query(
			VLNV const& designVlnv,
			VLNV const& componentVlnv,
			QString const& busName,
			bool includePortMaps) const
		{
			QueryResult result;
			if (!designVlnv.isValid())
			{
				result._ErrorTitle = QStringLiteral("VLNV error");
				result._ErrorDetail = QStringLiteral("Design VLNV is not valid.");
				return result;
			}

			if (_ProjectDesignHandler.isNull())
			{
				result._ErrorTitle = QStringLiteral("Design error");
				result._ErrorDetail = QStringLiteral("Could not load design model for %1.")
					.arg(designVlnv.toDisplayString());
				return result;
			}

			QSharedPointer<AL_IPXACTModels::Document> const document =
				_ProjectDesignHandler->getModel(designVlnv);
			QSharedPointer<AL_IPXACTModels::Design> const design =
				document.dynamicCast<AL_IPXACTModels::Design>();
			if (design.isNull())
			{
				result._ErrorTitle = QStringLiteral("Design error");
				result._ErrorDetail = QStringLiteral("Could not load design model for %1.")
					.arg(designVlnv.toDisplayString());
				return result;
			}

			QSharedPointer<AL_IPXACTModels::Component> const component = Local::LoadComponent(
				_ProjectLibraryHandler,
				_ProjectDesignHandler,
				componentVlnv);
			if (component.isNull())
			{
				result._ErrorTitle = QStringLiteral("Component error");
				result._ErrorDetail = QStringLiteral("Could not load component %1.")
					.arg(componentVlnv.toDisplayString());
				return result;
			}

			QSharedPointer<AL_IPXACTModels::BusInterface> const busInterface =
				Local::FindBusInterface(component, busName);
			if (busInterface.isNull())
			{
				result._ErrorTitle = QStringLiteral("Bus error");
				result._ErrorDetail = QStringLiteral("\"%1\" is not a boundary bus on the focused design.")
					.arg(busName);
				return result;
			}

			result._Ok = true;
			result._BusName = busInterface->name();
			if (includePortMaps)
			{
				result._PortMapLines = Local::PortMapLines(busInterface);
			}

			return result;
		}
	}
}
