#pragma once

#include <AL_Sim/Config/Loader/Base.h>
#include <AL_Sim/SDC/Property_in_DesignXml/ClockPin.h>
#include <AL_Sim/SDC/Property_in_DesignXml/FacadeOnePhysicalPin.h>
#include <AL_Sim/TestCase/Loader/Base.h>

namespace AL_Sim
{
	class AL_SIM_EXPORT Factory
	{
	public:
		// Changed: 16.11.2026 — Also forward the five remote repo roots. Linux ignores them.
		// Changed: 16.11.2026 — Return AL_Sim::Config::Loader::Base from the moved loader headers.
		// Changed: 16.11.2026 — repoAwmDir is the REPO_AWM root passed to the loader.
		// Changed: 16.11.2026 — The loader reads nested test_case and make_tb objects.
		/*!
		 * Create a JSON simulation config loader.
		 * Added: 14.11.2026
		 *
		 * The returned object is Config::Loader::Json. The caller owns it.
		 *
		 * @param [in] simCfgJsonPath Absolute path of awm.sim_cfg.json.
		 * @param [in] repoDesignDir Absolute REPO_DESIGN root.
		 * @param [in] repoSimDir Absolute REPO_SIM root.
		 * @param [in] repoImplDir Absolute REPO_IMPL root.
		 * @param [in] repoToolDir Absolute REPO_TOOL root.
		 * @param [in] repoAwmDir Absolute local REPO_AWM root.
		 * @param [in] remoteRepoDesignDir Absolute remote REPO_DESIGN root. Ignored on Linux.
		 * @param [in] remoteRepoSimDir Absolute remote REPO_SIM root. Ignored on Linux.
		 * @param [in] remoteRepoImplDir Absolute remote REPO_IMPL root. Ignored on Linux.
		 * @param [in] remoteRepoToolDir Absolute remote REPO_TOOL root. Ignored on Linux.
		 * @param [in] remoteRepoAwmDir Absolute remote REPO_AWM root. Ignored on Linux.
		 * @return Loader that reads test_case and test_bench from that JSON file.
		 */
		static QSharedPointer<Config::Loader::Base> CreateConfigLoader(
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
			const QString& remoteRepoAwmDir);

		// Changed: 16.11.2026 — Returns TestCase::Loader::Base and takes the resolved testcase directory.
		// Changed: 14.11.2026 — The returned loader exposes its rows through GetItemList().
		/*!
		 * Create a test_case.xml loader.
		 * Added: 14.11.2026
		 *
		 * The returned object is TestCase::Loader::Xml. The caller owns it.
		 * A missing or invalid file yields an empty item list.
		 * Each row's absolute path is testCaseDirectory plus the testcase name.
		 *
		 * @param [in] testCaseXmlPath Absolute path of test_case.xml.
		 * @param [in] testCaseDirectory Absolute testcase directory from testcase_path. Empty stores an empty path on each row.
		 * @return Loader that reads Testcases rows from that XML file.
		 */
		static QSharedPointer<TestCase::Loader::Base> CreateTestCase(
			const QString& testCaseXmlPath,
			const QString& testCaseDirectory);

		// Changed: 14.12.2026 — Drop id. clockName is the unique pin name.
		/*!
		 * Create one awm:clockPin.
		 * Added: 11.12.2026
		 *
		 * The caller owns the pointer. Empty strings stay empty.
		 *
		 * @param [in] clockName SDC clock name. Unique inside one awm:sdc.
		 * @param [in] objectType get_pins or get_ports.
		 * @param [in] objectInstanceHier SDC pin path relative to the TOP design.
		 * @return Clock pin. Empty strings are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::ClockPin> CreateSdcPropertyClockPin(
			const QString& clockName = QString(),
			const QString& objectType = QString(),
			const QString& objectInstanceHier = QString());

		// Changed: 11.12.2026 — Take QSharedPointer<ClockPin> instead of clock name, object type, and path.
		// Changed: 10.12.2026 — Renamed from CreateClkInInfo to CreateSdcPropertyClkInInfo.
		/*!
		 * Create one CLK_IN_INFO row.
		 * Added: 10.12.2026
		 *
		 * The caller owns the pointer. freqMHz stays a float.
		 *
		 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
		 * @param [in] freqMHz SDC Freq(MHz).
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return CLK_IN_INFO property. Empty strings and 0 are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::ClkInInfo> CreateSdcPropertyClkInInfo(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			float freqMHz = 0.0f,
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		// Changed: 11.12.2026 — Take QSharedPointer<ClockPin> instead of clock name and path.
		// Changed: 10.12.2026 — Renamed from CreateCmuDivInfo to CreateSdcPropertyCmuDivInfo.
		/*!
		 * Create one CMU_DIV_INFO row.
		 * Added: 10.12.2026
		 *
		 * The caller owns the pointer. sourceIdx and divide stay ints.
		 *
		 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
		 * @param [in] sourceIdx SDC Source_Idx. 0 is the first CMU_DIV_SRC_INFO row.
		 * @param [in] divide SDC Divide.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return CMU_DIV_INFO property. Empty strings and 0 are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::CmuDivInfo> CreateSdcPropertyCmuDivInfo(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			int sourceIdx = 0,
			int divide = 0,
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		// Changed: 11.12.2026 — Take QSharedPointer<ClockPin> instead of clock name, object type, and path.
		// Changed: 10.12.2026 — Renamed from CreateCmuDivSrcInfo to CreateSdcPropertyCmuDivSrcInfo.
		/*!
		 * Create one CMU_DIV_SRC_INFO row.
		 * Added: 10.12.2026
		 *
		 * The caller owns the pointer. List order is the Source_Idx of CMU_DIV_INFO.
		 *
		 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return CMU_DIV_SRC_INFO property. Empty strings are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::CmuDivSrcInfo> CreateSdcPropertyCmuDivSrcInfo(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		// Changed: 16.12.2026 — Optional ipClkKey is the IP_INST_LIST clock key.
		// Changed: 11.12.2026 — Take QSharedPointer<ClockPin> instead of clock name and path.
		// Changed: 10.12.2026 — Renamed from CreateCmuOutInfo to CreateSdcPropertyCmuOutInfo.
		/*!
		 * Create one CMU_OUT_INFO row.
		 * Added: 10.12.2026
		 *
		 * The caller owns the pointer. sourceIdx stays an int.
		 *
		 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
		 * @param [in] sourceIdx SDC Source_Idx. 0 is the first CMU_OUT_SRC_INFO row.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @param [in] ipClkKey IP_INST_LIST IP_CLK_KEY. Empty when unset.
		 * @return CMU_OUT_INFO property. Empty strings and 0 are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::CmuOutInfo> CreateSdcPropertyCmuOutInfo(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			int sourceIdx = 0,
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString(),
			const QString& ipClkKey = QString());

		// Changed: 11.12.2026 — Take QSharedPointer<ClockPin> instead of clock name, object type, and path.
		// Changed: 10.12.2026 — Renamed from CreateCmuOutSrcInfo to CreateSdcPropertyCmuOutSrcInfo.
		/*!
		 * Create one CMU_OUT_SRC_INFO row.
		 * Added: 10.12.2026
		 *
		 * The caller owns the pointer. List order is the Source_Idx of CMU_OUT_INFO.
		 *
		 * @param [in] clockPin Shared pin. Null leaves the pin fields empty.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return CMU_OUT_SRC_INFO property. Empty strings are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::CmuOutSrcInfo> CreateSdcPropertyCmuOutSrcInfo(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		/*!
		 * Create one RST_SYNC_FF_OBJ pin.
		 * Added: 12.12.2026
		 *
		 * The caller owns the pointer. Empty strings stay empty.
		 *
		 * @param [in] objectInstanceHier SDC pin path. Empty until the design XML assigns one.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return Reset-sync pin. Empty strings are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::RstSyncFfObj> CreateSdcPropertyRstSyncFfObj(
			const QString& objectInstanceHier = QString(),
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		/*!
		 * Create one IDEAL_NET_OBJ pin.
		 * Added: 12.12.2026
		 *
		 * The caller owns the pointer. Empty strings stay empty.
		 *
		 * @param [in] objectType get_pins or get_ports.
		 * @param [in] objectInstanceHier SDC pin path. Empty until the design XML assigns one.
		 * @param [in] componentRef Design instance name, or @top.
		 * @param [in] busRef Bus interface name.
		 * @param [in] logicalPort Logical port name.
		 * @param [in] physicalPort Physical port name.
		 * @return Ideal-network pin. Empty strings are stored as given.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::IdealNetObj> CreateSdcPropertyIdealNetObj(
			const QString& objectType = QString(),
			const QString& objectInstanceHier = QString(),
			const QString& componentRef = QString(),
			const QString& busRef = QString(),
			const QString& logicalPort = QString(),
			const QString& physicalPort = QString());

		// Changed: 12.12.2026 — Also store the reset-sync pin and the ideal-network pin.
		// Changed: 11.12.2026 — Return FacadeOnePhysicalPin and store one ClockPin with the five rows.
		// Changed: 10.12.2026 — Renamed from CreateFacade to CreateSdcPropertyFacade.
		/*!
		 * Create the SDC property facade for one port map.
		 * Added: 10.12.2026
		 *
		 * The caller owns the facade. The pin and the five row pointers are stored as given.
		 *
		 * @param [in] clockPin This physical port's one clock pin.
		 * @param [in] clkInInfo CLK_IN_INFO row.
		 * @param [in] cmuDivInfo CMU_DIV_INFO row.
		 * @param [in] cmuDivSrcInfo CMU_DIV_SRC_INFO row.
		 * @param [in] cmuOutInfo CMU_OUT_INFO row.
		 * @param [in] cmuOutSrcInfo CMU_OUT_SRC_INFO row.
		 * @param [in] rstSyncFfObj RST_SYNC_FF_OBJ pin. Null when this port is not marked.
		 * @param [in] idealNetObj IDEAL_NET_OBJ pin. Null when this port is not marked.
		 * @return Facade that returns that pin and those shared pointers.
		 */
		static QSharedPointer<SDC::Property_in_DesignXml::FacadeOnePhysicalPin> CreateSdcPropertyFacade(
			const QSharedPointer<SDC::Property_in_DesignXml::ClockPin>& clockPin,
			const QSharedPointer<SDC::Property_in_DesignXml::ClkInInfo>& clkInInfo,
			const QSharedPointer<SDC::Property_in_DesignXml::CmuDivInfo>& cmuDivInfo,
			const QSharedPointer<SDC::Property_in_DesignXml::CmuDivSrcInfo>& cmuDivSrcInfo,
			const QSharedPointer<SDC::Property_in_DesignXml::CmuOutInfo>& cmuOutInfo,
			const QSharedPointer<SDC::Property_in_DesignXml::CmuOutSrcInfo>& cmuOutSrcInfo,
			const QSharedPointer<SDC::Property_in_DesignXml::RstSyncFfObj>& rstSyncFfObj,
			const QSharedPointer<SDC::Property_in_DesignXml::IdealNetObj>& idealNetObj);
	};

}
