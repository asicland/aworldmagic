#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Loader/Json.h>
#include <AL_Sim/Factory/Factory.h>
#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>
#include <AL_Sim/SDC/Property_in_DesignXml/FacadeOnePhysicalPin.h>
#include <AL_Sim/SDC/Property_in_DesignXml/IdealNetObj.h>
#include <AL_Sim/SDC/Property_in_DesignXml/RstSyncFfObj.h>
#include <AL_Sim/TestCase/Loader/Xml.h>

namespace AL_Sim
{
	//-----
	// Function: Factory::CreateConfigLoader()
	// Changed: 16.11.2026 — Forward the remote repo roots to Config::Loader::Json.
	// Changed: 16.11.2026 — Construct AL_Sim::Config::Loader::Json and return Config::Loader::Base.
	// Changed: 16.11.2026 — Forward the REPO_AWM root to ConfigLoader::Json.
	// Date: 14.11.2026
	// Returns a JSON loader as the abstract ConfigLoader::Base.
	//-----
	QSharedPointer<Config::Loader::Base> Factory::CreateConfigLoader(
		const QString& simCfgJsonPath,
		const QString& repoDesignDir,
		const QString& repoSimDir,
		const QString& repoImplDir,
		const QString& repoToolDir,
		const QString& repoAwmDir,
		const QString& remoteRepoDesignDir,
		const QString& remoteRepoSimDir,
		const QString& remoteRepoImplDir,
		const QString& remoteRepoToolDir,
		const QString& remoteRepoAwmDir)
	{
		return QSharedPointer<Config::Loader::Base>(new Config::Loader::Json(
			simCfgJsonPath,
			repoDesignDir,
			repoSimDir,
			repoImplDir,
			repoToolDir,
			repoAwmDir,
			remoteRepoDesignDir,
			remoteRepoSimDir,
			remoteRepoImplDir,
			remoteRepoToolDir,
			remoteRepoAwmDir));
	}

	//-----
	// Function: Factory::CreateTestCase()
	// Changed: 16.11.2026 — Return TestCase::Loader::Xml and pass the testcase directory through.
	// Date: 14.11.2026
	// Returns an XML testcase list as the abstract TestCase::Loader::Base.
	//-----
	QSharedPointer<TestCase::Loader::Base> Factory::CreateTestCase(
		const QString& testCaseXmlPath,
		const QString& testCaseDirectory)
	{
		return QSharedPointer<TestCase::Loader::Base>(new TestCase::Loader::Xml(testCaseXmlPath, testCaseDirectory));
	}

	//-----
	// Function: Factory::CreateSdcPropertyClockPin()
	// Changed: 14.12.2026 — Drop id. clockName is the unique pin name.
	// Date: 11.12.2026
	// Returns one awm:clockPin. The caller owns the pointer.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::ClockPin> Factory::CreateSdcPropertyClockPin(
		const QString& clockName,
		const QString& objectType,
		const QString& objectInstanceHier)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::ClockPin>(new SDC::Property_in_DesignXml::ClockPin(
			clockName,
			objectType,
			objectInstanceHier));
	}

	//-----
	// Function: Factory::CreateSdcPropertyClkInInfo()
	// Changed: 11.12.2026 — Pass the shared ClockPin instead of name, type, and path strings.
	// Changed: 10.12.2026 — Renamed from CreateClkInInfo.
	// Date: 10.12.2026
	// Returns a CLK_IN_INFO row. The caller owns the pointer. freqMHz stays a float.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::ClkInInfo> Factory::CreateSdcPropertyClkInInfo(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		float freqMHz,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::ClkInInfo>(new SDC::Property_in_DesignXml::ClkInInfo(
			clockPin,
			freqMHz,
			componentRef,
			busRef,
			logicalPort,
			physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyCmuDivInfo()
	// Changed: 11.12.2026 — Pass the shared ClockPin instead of name and path strings.
	// Changed: 10.12.2026 — Renamed from CreateCmuDivInfo.
	// Date: 10.12.2026
	// Returns a CMU_DIV_INFO row. sourceIdx and divide stay ints.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::CmuDivInfo> Factory::CreateSdcPropertyCmuDivInfo(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		int sourceIdx,
		int divide,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::CmuDivInfo>(new SDC::Property_in_DesignXml::CmuDivInfo(
			clockPin,
			sourceIdx,
			divide,
			componentRef,
			busRef,
			logicalPort,
			physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyCmuDivSrcInfo()
	// Changed: 11.12.2026 — Pass the shared ClockPin instead of name, type, and path strings.
	// Changed: 10.12.2026 — Renamed from CreateCmuDivSrcInfo.
	// Date: 10.12.2026
	// Returns a CMU_DIV_SRC_INFO row. List order is the divider Source_Idx.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::CmuDivSrcInfo> Factory::CreateSdcPropertyCmuDivSrcInfo(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::CmuDivSrcInfo>(new SDC::Property_in_DesignXml::CmuDivSrcInfo(
			clockPin,
			componentRef,
			busRef,
			logicalPort,
			physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyCmuOutInfo()
	// Changed: 16.12.2026 — Pass ipClkKey through to the CMU_OUT_INFO row.
	// Changed: 11.12.2026 — Pass the shared ClockPin instead of name and path strings.
	// Changed: 10.12.2026 — Renamed from CreateCmuOutInfo.
	// Date: 10.12.2026
	// Returns a CMU_OUT_INFO row. sourceIdx stays an int.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::CmuOutInfo> Factory::CreateSdcPropertyCmuOutInfo(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		int sourceIdx,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort,
		const QString& ipClkKey)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::CmuOutInfo>(new SDC::Property_in_DesignXml::CmuOutInfo(
			clockPin,
			sourceIdx,
			componentRef,
			busRef,
			logicalPort,
			physicalPort,
			ipClkKey));
	}

	//-----
	// Function: Factory::CreateSdcPropertyCmuOutSrcInfo()
	// Changed: 11.12.2026 — Pass the shared ClockPin instead of name, type, and path strings.
	// Changed: 10.12.2026 — Renamed from CreateCmuOutSrcInfo.
	// Date: 10.12.2026
	// Returns a CMU_OUT_SRC_INFO row. List order is the output Source_Idx.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::CmuOutSrcInfo> Factory::CreateSdcPropertyCmuOutSrcInfo(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::CmuOutSrcInfo>(new SDC::Property_in_DesignXml::CmuOutSrcInfo(
			clockPin,
			componentRef,
			busRef,
			logicalPort,
			physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyRstSyncFfObj()
	// Date: 12.12.2026
	// Returns one RST_SYNC_FF_OBJ pin. The caller owns the pointer.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::RstSyncFfObj> Factory::CreateSdcPropertyRstSyncFfObj(
		const QString& objectInstanceHier,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::RstSyncFfObj>(
			new SDC::Property_in_DesignXml::RstSyncFfObj(
				objectInstanceHier,
				componentRef,
				busRef,
				logicalPort,
				physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyIdealNetObj()
	// Date: 12.12.2026
	// Returns one IDEAL_NET_OBJ pin. The caller owns the pointer.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::IdealNetObj> Factory::CreateSdcPropertyIdealNetObj(
		const QString& objectType,
		const QString& objectInstanceHier,
		const QString& componentRef,
		const QString& busRef,
		const QString& logicalPort,
		const QString& physicalPort)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::IdealNetObj>(
			new SDC::Property_in_DesignXml::IdealNetObj(
				objectType,
				objectInstanceHier,
				componentRef,
				busRef,
				logicalPort,
				physicalPort));
	}

	//-----
	// Function: Factory::CreateSdcPropertyFacade()
	// Changed: 12.12.2026 — Store the reset-sync pin and the ideal-network pin with the five rows.
	// Changed: 11.12.2026 — Return FacadeOnePhysicalPin and store one ClockPin with the five rows.
	// Changed: 10.12.2026 — Renamed from CreateFacade.
	// Date: 10.12.2026
	// Returns a facade that stores the five SDC property shared pointers.
	//-----
	QSharedPointer<SDC::Property_in_DesignXml::FacadeOnePhysicalPin> Factory::CreateSdcPropertyFacade(
		const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
		const QSharedPointer<SDC::Property_in_DesignXml::ClkInInfo>& clkInInfo,
		const QSharedPointer<SDC::Property_in_DesignXml::CmuDivInfo>& cmuDivInfo,
		const QSharedPointer<SDC::Property_in_DesignXml::CmuDivSrcInfo>& cmuDivSrcInfo,
		const QSharedPointer<SDC::Property_in_DesignXml::CmuOutInfo>& cmuOutInfo,
		const QSharedPointer<SDC::Property_in_DesignXml::CmuOutSrcInfo>& cmuOutSrcInfo,
		const QSharedPointer<SDC::Property_in_DesignXml::RstSyncFfObj>& rstSyncFfObj,
		const QSharedPointer<SDC::Property_in_DesignXml::IdealNetObj>& idealNetObj)
	{
		return QSharedPointer<SDC::Property_in_DesignXml::FacadeOnePhysicalPin>(
			new SDC::Property_in_DesignXml::FacadeOnePhysicalPin(
				clockPin,
				clkInInfo,
				cmuDivInfo,
				cmuDivSrcInfo,
				cmuOutInfo,
				cmuOutSrcInfo,
				rstSyncFfObj,
				idealNetObj));
	}

}
