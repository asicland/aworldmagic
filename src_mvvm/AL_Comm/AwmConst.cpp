#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/AwmConst.h>

#if (AWM_OS == AWM_OS_WIN)
#include "AwmConst_Win.hpp"
#elif (AWM_OS == AWM_OS_LINUX)
#include "AwmConst_Linux.hpp"
#endif

static AwmConst* _Inst = NULL;

void AwmConst::CreateInst()
{
#if (AWM_OS==AWM_OS_WIN)
	_Inst = new AwmConst_Win();
#elif (AWM_OS==AWM_OS_LINUX)
	_Inst = new AwmConst_Linux();
#else
#error "ERROR: Select OS"
#endif
}

const AwmConst* AwmConst::Inst() { return _Inst; }

AwmConst::AwmConst(const QString& baseLayOutName, const QString& awmDataRootPath, const QString& userId, const QString& machineName, const QString& osPlatformName) :
	_DesignVlnvLibraryName_system("system")
	, _DesignVlnvLibraryName_chip("chip")
	, _DesignVlnvLibraryName_platform("platform")
	, _BaseLayOutName(baseLayOutName)
	, _AwmDataRootPath(awmDataRootPath)
	, _AwmDataRootPath_ini(awmDataRootPath + "/ini")
	, _OrganizationName("Asicland")
	, _UserID(userId)
	, _MachineName(machineName)
	, _OSPlatformName(osPlatformName)
#ifdef _DEBUG
	, _IsDebugMode("true")
#else
	, _IsDebugMode("false")
#endif
	, _RemoteServerName(QStringLiteral("soc_awm"))
	, _RemoteServerAlDkPathName(QStringLiteral("/home/awmroot/AL_DK"))
	, _RemoteServerTsmcDkPathName(QStringLiteral("/home/awmroot/TSMC_DK"))
{

}

QString AwmConst::getAwmDebugName() const
{
	return "AWM_DEBUG";
}

//////////////////////////////////////////////////////
//VLNV Name
const QString& AwmConst::GetDesignVlnvLibraryName_system() const
{
	return _DesignVlnvLibraryName_system;
}

const QString& AwmConst::GetDesignVlnvLibraryName_chip() const
{
	return _DesignVlnvLibraryName_chip;
}

const QString& AwmConst::GetDesignVlnvLibraryName_platform() const
{
	return _DesignVlnvLibraryName_platform;
}


//////////////////////////////////////////////////////
//Argname

QString AwmConst::getArgName_prjpath() const
{
	return "-prjpath";
}

QString AwmConst::getArgName_vlnv_vendor() const
{
	return "-vendor";
}

QString AwmConst::getArgName_vlnv_library() const
{
	return "-library";
}

QString AwmConst::getArgName_vlnv_name() const
{
	return "-name";
}

QString AwmConst::getArgName_vlnv_version() const
{
	return "-version";
}

QString AwmConst::getArgName_cpu_type() const
{
	return "-cpu-type";
}

QString AwmConst::getArgName_vlnv_design_vendor() const
{
	return "-dvendor";
}

QString AwmConst::getArgName_vlnv_design_library() const
{
	return "-dlibrary";
}

QString AwmConst::getArgName_vlnv_design_name() const
{
	return "-dname";
}

QString AwmConst::getArgName_vlnv_design_version() const
{
	return "-dversion";
}

QString AwmConst::getArgName_io_mode() const
{
	return "-io-mode";
}

QString AwmConst::getArgName_io_display_name() const
{
	return "-io-display-name";
}

QString AwmConst::getArgName_simulation_tescase() const
{
	return "-testcase";
}

int AwmConst::getExitCode_Success() const
{
	return 0;
}

int AwmConst::getExitCode_Fail() const
{
	return -1;
}
int AwmConst::getExitCode_Unknown() const
{
	return 9999;
}

///////////////////////////////////////////
// xml tag
///////////////////////////////////////////
QString AwmConst::getXmlTagName_kactus2_interfaceGraphics() const
{
	return "kactus2:interfaceGraphics";
	//return "awm_interfaceGraphics";
}
QString AwmConst::getXmlTagName_kactus2_interfaceGraphics_name() const
{
	return "kactus2:name";
	//return "awm_name";
}
QString AwmConst::getXmlTagName_kactus2_interfaceGraphics_position() const
{
	return "kactus2:position";
	//return "awm_position";
}
QString AwmConst::getXmlTagName_kactus2_interfaceGraphics_direction() const
{
	return "kactus2:direction";
	//return "awm_direction";
}

///////////////////////////////////////////
// EMainMenu Recursive
///////////////////////////////////////////

int AwmConst::GetEMainMenuDesignCount() const
{
	int first = (int)EMainMenu::Design_Verilog_Generator;
	int last = (int)EMainMenu::Design_Fit_Document_to_View;
	
	return last - first + 1;
}

EMainMenu AwmConst::GetEMainMenuDesignFromIdx(int idx) const
{
	int first = (int)EMainMenu::Design_Verilog_Generator;
	return (EMainMenu)(first + idx);
}


//ECpuType
int AwmConst::GetECpuTypeCount() const
{
	int first = (int)ECpuType::Unknown;
	// Changed: 25.08.2026 — Include ECpuType::Custom in the enum span.
	// Changed: 22.09.2026 — Drop CA53; last is Custom.
	int last = (int)ECpuType::Custom;

	return last - first + 1;
}

QString AwmConst::GetECpuTypeToString(ECpuType cpuType) const
{
	QString s;
	switch (cpuType)
	{
		case ECpuType::Unknown: s = "Unknown"; break;
		case ECpuType::CM0: s = "CM0"; break;
		case ECpuType::CM3: s = "CM3"; break;
		case ECpuType::RISC_V: s = "RISC-V"; break;
		// Added: 25.08.2026 — Display name for Custom CPU type.
		case ECpuType::Custom: s = "Custom"; break;
	}
	return s;
}

QString AwmConst::GetECpuTypeToPyArgString(ECpuType cpuType) const
{
	QString s;
	switch (cpuType)
	{
	case ECpuType::Unknown: s = "Unknown"; break;
	case ECpuType::CM0: s = "cm0"; break;
	case ECpuType::CM3: s = "cm3"; break;
	case ECpuType::RISC_V: s = "riscv"; break;
	// Added: 25.08.2026 — Python arg token for Custom.
	case ECpuType::Custom: s = "custom"; break;
	}
	return s;
}

ECpuType AwmConst::GetECpuTypeFromString(const QString& cpuTypeString) const
{
	ECpuType cpuType;

	if (cpuTypeString == "CM0")
	{
		cpuType = ECpuType::CM0;
	}
	else if (cpuTypeString == "CM3")
	{
		cpuType = ECpuType::CM3;
	}
	else if (cpuTypeString == "RISC-V")
	{
		cpuType = ECpuType::RISC_V;
	}
	// Added: 25.08.2026 — Map New Project combo "Custom" to ECpuType::Custom.
	else if (cpuTypeString == "Custom")
	{
		cpuType = ECpuType::Custom;
	}
	else {
		cpuType = ECpuType::Unknown;
	}

	return cpuType;
}

QString AwmConst::ConvertECpuTypeToTemplateVendor(ECpuType cpuType) const
{
	QString s;
	switch (cpuType)
	{
		case ECpuType::Unknown: s = "Unknown"; break;
		case ECpuType::CM0: s = "template_cm0"; break;
		case ECpuType::CM3: s = "template_cm3"; break;
		case ECpuType::RISC_V: s = "template_riscv"; break;
		// Added: 25.08.2026 — IP-XACT vendor seed name inside template_empty designs.
		// Changed: 22.09.2026 — Folders are template_custom_v*; seed token stays template_empty.
		case ECpuType::Custom: s = "template_empty"; break;
		default:
			Q_ASSERT(false);
	}
	return s;
}

QString AwmConst::ConvertECpuTypeToVersion(ECpuType cpuType) const
{
	QString s;
	switch (cpuType)
	{
		case ECpuType::Unknown: s = "1.0"; break;
		case ECpuType::CM0: s = "1.0"; break;
		case ECpuType::CM3: s = "1.0"; break;
		case ECpuType::RISC_V: s = "1.0"; break;
		// Added: 25.08.2026 — Default design version for Custom template.
		case ECpuType::Custom: s = "1.0"; break;
		default:
			Q_ASSERT(false);
	}
	return s;
}

// Changed: 04.11.2026 — Name the three Project Design validator work types.
QString AwmConst::ConvertEWorkTypeToString(EWorkType eWorkType) const
{
	QString s;
	switch (eWorkType) {

		case EWorkType::App: s = "App"; break;
		case EWorkType::Python: s = "Python"; break;

		case EWorkType::Simulation_TestCaseBuild: s = "Simulation_TestCaseBuild"; break;
		case EWorkType::Simulation_MakeTestBench: s = "Simulation_MakeTestBench"; break;
		case EWorkType::Simulation_SyncRemoteProject: s = "Simulation_SyncRemoteProject"; break;
		case EWorkType::Simulation_TestCaseRegression: s = "Simulation_TestCaseRegression"; break;

		case EWorkType::Synthesis_Analyze: s = "Synthesis_Analyze"; break;
		case EWorkType::Synthesis_Elaborate: s = "Synthesis_Elaborate"; break;
		case EWorkType::Synthesis_Compile: s = "Synthesis_Compile"; break;
		case EWorkType::Synthesis_make_syn: s = "Synthesis_make_syn"; break;
		case EWorkType::Synthesis_generate_syn_list_f: s = "Synthesis_generate_syn_list_f"; break;
		// Added: 13.09.2026 — Generate SDC menu stub work type label.
		case EWorkType::Synthesis_GenerateSdc: s = "Synthesis_GenerateSdc"; break;

		case EWorkType::GlobalLibrary_NewBus: s = "GlobalLibrary_NewBus"; break;
		case EWorkType::GlobalLibrary_NewComponent: s = "GlobalLibrary_NewComponent"; break;

		// Added: 25.08.2026 — Project Library New IO / New IP work log labels.
		case EWorkType::ProjectLibrary_NewBus: s = "ProjectLibrary_NewBus"; break;
		case EWorkType::ProjectLibrary_NewComponent: s = "ProjectLibrary_NewComponent"; break;

		case EWorkType::Design_GlobalLibaray: s = "Design_GlobalLibaray"; break;
		case EWorkType::Design_ProjectLibaray: s = "Design_ProjectLibaray"; break;
		case EWorkType::Design_ProjectDesign: s = "Design_ProjectDesign"; break;

		case EWorkType::Project_Create: s = "Project_Create"; break;

		case EWorkType::Validator_PortMap_GlobalLibrary: s = "Validator_PortMap_GlobalLibrary"; break;
		case EWorkType::Validator_PortMap_ProjectLibrary: s = "Validator_PortMap_ProjectLibrary"; break;

		case EWorkType::Validator_AbstractionType_GlobalLibrary: s = "Validator_AbstractionType_GlobalLibrary"; break;
		case EWorkType::Validator_AbstractionType_ProjectLibrary: s = "Validator_AbstractionType_ProjectLibrary"; break;

		case EWorkType::Validator_AbstractionDefinition_GlobalLibrary: s = "Validator_AbstractionDefinition_GlobalLibrary"; break;
		case EWorkType::Validator_AbstractionDefinition_ProjectLibrary: s = "Validator_AbstractionDefinition_ProjectLibrary"; break;

		// Added: 04.11.2026 — Project Design validator work-type names.
		case EWorkType::Validator_PortMap_ProjectDesign: s = "Validator_PortMap_ProjectDesign"; break;
		case EWorkType::Validator_AbstractionType_ProjectDesign: s = "Validator_AbstractionType_ProjectDesign"; break;
		case EWorkType::Validator_AbstractionDefinition_ProjectDesign: s = "Validator_AbstractionDefinition_ProjectDesign"; break;

		default:
			Q_ASSERT(false);

	}

	return s;
}

QString AwmConst::ConvertEProjectMainDirectoryToName(EProjectMainDirectory eProjectMainDirectory) const
{
	switch (eProjectMainDirectory)
	{
	case EProjectMainDirectory::AWM:
		return QStringLiteral("awm");
	case EProjectMainDirectory::Design:
		return QStringLiteral("design");
	case EProjectMainDirectory::Impl:
		return QStringLiteral("impl");
	case EProjectMainDirectory::Sim:
		return QStringLiteral("sim");
	case EProjectMainDirectory::Tool:
		return QStringLiteral("tool");
	default:
		Q_ASSERT(false);
		return QString();
	}
}

QString AwmConst::MainDirectoryName(ECpuType eCpu, EProjectMainDirectory eProjectMainDirectory) const
{
	QString templateName = this->ConvertECpuTypeToTemplateVendor(eCpu);
	QString dirName = this->ConvertEProjectMainDirectoryToName(eProjectMainDirectory);

	return QStringLiteral("%1_%2").arg(templateName).arg(dirName);
}

QStringList AwmConst::MainDirectoryNameList(ECpuType cpuType) const
{
	QStringList list;
	const int first = static_cast<int>(EProjectMainDirectory::AWM);
	const int last = static_cast<int>(EProjectMainDirectory::Tool);
	for (int i = first; i <= last; ++i) {
		list.append(this->MainDirectoryName(cpuType, static_cast<EProjectMainDirectory>(i)));
	}
	return list;
}

QString AwmConst::MainDirectoryName(QString verdor, EProjectMainDirectory eProjectMainDirectory) const
{
	QString dirName = this->ConvertEProjectMainDirectoryToName(eProjectMainDirectory);

	return QStringLiteral("%1_%2").arg(verdor).arg(dirName);
}

QStringList AwmConst::MainDirectoryNameList(QString vendor) const
{
	QStringList list;
	const int first = static_cast<int>(EProjectMainDirectory::AWM);
	const int last = static_cast<int>(EProjectMainDirectory::Tool);
	for (int i = first; i <= last; ++i) {
		list.append(this->MainDirectoryName(vendor, static_cast<EProjectMainDirectory>(i)));
	}
	return list;
}

const QString& AwmConst::GetBaseLayOutName() const
{
	return _BaseLayOutName;
}

const QString& AwmConst::GetAwmDataRootPath() const
{
	return _AwmDataRootPath;
}

const QString& AwmConst::GetAwmDataRootPath_ini() const
{
	return _AwmDataRootPath_ini;
}

const QString& AwmConst::GetOrganizationName() const
{
	return _OrganizationName;
}

const QString& AwmConst::GetUserID() const
{
	return _UserID;
}


//-----
// Function: AwmConst::GetRemoveServerAddr_soc_awm()
// Date: 27.11.2026
// Fixed soc_awm TCP address. AWM_SERVER does not select this value.
//-----
const QString& AwmConst::GetRemoveServerAddr_soc_awm() const
{
	static const QString addr = QStringLiteral("192.168.0.81");
	return addr;
}

//-----
// Function: AwmConst::GetRemoveServerPort_soc_awm()
// Date: 27.11.2026
// Fixed soc_awm TCP port. AWM_SERVER does not select this value.
//-----
int AwmConst::GetRemoveServerPort_soc_awm() const
{
	return 29830;
}

//-----
// Function: AwmConst::GetRemoveServerAddr_sw02()
// Date: 27.11.2026
// Fixed sw02 TCP address. AWM_SERVER does not select this value.
//-----
const QString& AwmConst::GetRemoveServerAddr_sw02() const
{
	static const QString addr = QStringLiteral("10.10.10.224");
	return addr;
}

//-----
// Function: AwmConst::GetRemoveServerPort_sw02()
// Date: 27.11.2026
// Fixed sw02 TCP port. AWM_SERVER does not select this value.
//-----
int AwmConst::GetRemoveServerPort_sw02() const
{
	return 29829;
}

const QString& AwmConst::GetMachineName() const
{
	return _MachineName;
}

const QString& AwmConst::GetOsPlatformName() const
{
	return _OSPlatformName;
}

const bool AwmConst::IsDebug() const
{
	return _IsDebugMode;
}

//-----------------------------------------------------------------------------
// Function: AwmConst::Get_RemoteServer_Name()
// Date: 05.06.2026
// Fixed remote build server host identifier (soc_awm).
//-----------------------------------------------------------------------------
const QString& AwmConst::Get_RemoteServer_Name() const
{
	return _RemoteServerName;
}

//-----------------------------------------------------------------------------
// Function: AwmConst::Get_RemoteServer_AL_DK_PathName()
// Date: 05.06.2026
// Fixed remote AL DK root on soc_awm.
//-----------------------------------------------------------------------------
const QString& AwmConst::Get_RemoteServer_AL_DK_PathName() const
{
	return _RemoteServerAlDkPathName;
}

//-----------------------------------------------------------------------------
// Function: AwmConst::Get_RemoteServer_TSMC_DK_PathName()
// Date: 05.06.2026
// Fixed remote TSMC DK root on soc_awm.
//-----------------------------------------------------------------------------
const QString& AwmConst::Get_RemoteServer_TSMC_DK_PathName() const
{
	return _RemoteServerTsmcDkPathName;
}

