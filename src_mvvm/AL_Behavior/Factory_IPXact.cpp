#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/IPXact/Connection.h>
#include <AL_Behavior/IPXact/VerilogGenerator.h>
#include <AL_Behavior/IPXact/GlobalLibrary.h>
#include <AL_Behavior/IPXact/CopyGLibToPrjLib.h>
#include <AL_Behavior/IPXact/CopyGLibToGLib.h>

#include <AL_Behavior/IPXact/ProjectDesign/Library/Chip.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/Platform.h>
#include <AL_Behavior/IPXact/ProjectDesign/Library/System.h>

#include <AL_Behavior/IPXact/ProjectDesign/ComponentTemp.h>
#include <AL_Behavior/IPXact/ProjectDesign/DesignR.h>
#include <AL_Behavior/IPXact/ProjectDesign/ComponentExcel.h>
#include <AL_Behavior/IPXact/ProjectDesign/CopyToDesign.h>
#include <AL_Behavior/IPXact/ProjectDesign/NewDesign.h>
#include <AL_Behavior/IPXact/ProjectDesign/DeleteDesign.h>

#include <AL_Behavior/IPXact/ProjectLibrary/ComponentR.h>
#include <AL_Behavior/IPXact/ProjectLibrary/PrjLibComponentExcel.h>
#include <AL_Behavior/IPXact/ProjectLibrary/BusR.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		QSharedPointer<AL_Interface::BehaviorIPXact_Connection> Factory::Connection()
		{
			QSharedPointer<AL_Interface::BehaviorIPXact_Connection> obj(new AL_Behavior::IPXact::Connection());
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_DesignComponentTemp1> Factory::DesignComponent(
			)
		{
			QSharedPointer<AL_Interface::BehaviorIPXact_DesignComponentTemp1> obj(new AL_Behavior::IPXact::ProjectDesign::ComponentTemp());
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> Factory::ProjectDesignDesignR(
			QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR>(
				new AL_Behavior::IPXact::ProjectDesign::DesignR(ipxActDesign, projectDesignHandler, projectLibraryHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> Factory::VerilogGenerator()
		{
			QSharedPointer<AL_Interface::BehaviorIPXact_VerilogGenerator> obj(new AL_Behavior::IPXact::VerilogGenerator());
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> Factory::GlobalLibrary(QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> libraryHandler)
		{
			QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibrary> obj(new AL_Behavior::IPXact::GlobalLibrary(libraryHandler));
			return obj;
		}

		//-----
		// Function: Factory::ProjectLibraryCopy()
		// Date: 11.09.2026
		// Behavior for G-Lib → Prj-Lib Component/Bus copy with progress.
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary> Factory::ProjectLibraryCopy(
			QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibrary>(
				new AL_Behavior::IPXact::CopyGLibToPrjLib(globalHandler, projectHandler));
		}

		//-----
		// Function: Factory::GlobalLibraryCopy()
		// Date: 13.09.2026
		// Behavior for G-Lib → G-Lib Component/Bus copy with progress.
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibraryCopy> Factory::GlobalLibraryCopy(
			QSharedPointer<AL_KactusAPI::GlobalLibraryHandler> globalHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_GlobalLibraryCopy>(
				new AL_Behavior::IPXact::CopyGLibToGLib(globalHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR> Factory::DesignR(
			QSharedPointer<AL_IPXACTModels::Design const> ipxActDesign,
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDesignR>(
				new AL_Behavior::IPXact::ProjectDesign::DesignR(ipxActDesign, projectDesignHandler, projectLibraryHandler));
		}

		
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentPlatform> Factory::PlatformComponent(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentPlatform>(
				new AL_Behavior::IPXact::ProjectDesign::Library::Platform(projectDesignHandler, projectLibraryHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentChip> Factory::ChipComponent(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentChip>(
				new AL_Behavior::IPXact::ProjectDesign::Library::Chip(projectDesignHandler, projectLibraryHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentSystem> Factory::SystemComponent(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignComponentSystem>(
				new AL_Behavior::IPXact::ProjectDesign::Library::System(projectDesignHandler, projectLibraryHandler));
		}

		//-----
		// Function: Factory::ProjectDesignExcel()
		// Date: 14.09.2026
		// Behavior for Project Design Component Excel export/import (same sheets as G-Lib).
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel> Factory::ProjectDesignExcel(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignExcel>(
				new AL_Behavior::IPXact::ProjectDesign::ComponentExcel(projectDesignHandler));
		}

		//-----
		// Function: Factory::ProjectDesignCopy()
		// Date: 15.09.2026
		// Behavior for Copy to Design (Component + Design + DesignCfg + files).
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignCopy> Factory::ProjectDesignCopy(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignCopy>(
				new AL_Behavior::IPXact::ProjectDesign::CopyToDesign(projectDesignHandler));
		}

		//-----
		// Function: Factory::ProjectDesignNew()
		// Date: 17.09.2026
		// Behavior for Project Design New Design (Component + Design + DesignCfg).
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew> Factory::ProjectDesignNew(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignNew>(
				new AL_Behavior::IPXact::ProjectDesign::NewDesign(projectDesignHandler));
		}

		//-----
		// Function: Factory::ProjectDesignDelete()
		// Date: 17.09.2026
		// Behavior for Delete this Design (Component + Design + DesignCfg + folder).
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDelete> Factory::ProjectDesignDelete(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectDesignDelete>(
				new AL_Behavior::IPXact::ProjectDesign::DeleteDesign(projectDesignHandler));
		}


		//-----
		// Function: Factory::ProjectLibraryExcel()
		// Date: 22.10.2026
		// Behavior for Project Library Component Excel export/import (same sheets as G-Lib).
		//-----
		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel> Factory::ProjectLibraryExcel(
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryExcel>(
				new AL_Behavior::IPXact::ProjectLibrary::ComponentExcel(projectLibraryHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryComponentR> Factory::ComponentR(
			QSharedPointer<AL_IPXACTModels::Component const> ipxActComponent,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryComponentR>(
				new AL_Behavior::IPXact::ProjectLibrary::ComponentR(ipxActComponent, projectLibraryHandler));
		}

		QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryBusR> Factory::BusR(
			QSharedPointer<AL_IPXACTModels::BusDefinition const> ipxActBusDefinition,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<AL_Interface::BehaviorIPXact_ProjectLibraryBusR>(
				new AL_Behavior::IPXact::ProjectLibrary::BusR(ipxActBusDefinition, projectLibraryHandler));
		}

	} // end of 'namespace IPXact'

} // end of 'namespace AL_Behavior'



