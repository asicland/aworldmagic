#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>

#include <AL_Comm/Props/AwmProperties.h>
#include "AwmProperties_Win.hpp"
#include "AwmProperties_Linux.hpp"
#include "AwmPropertiesDefine.h"

#define INIPropName_Library_Locations  "Library/Locations"
#define INIPropName_Library_DefaultLocation  "Library/DefaultLocation"
#define INIPropName_Library_ActiveLocations  "Library/ActiveLocations"


static AwmProperties* _Inst = NULL;
static QString _ServerAddr = QStringLiteral(ETX_AWM_ADDR);

void AwmProperties::CreateInst()
{
#if (AWM_OS==AWM_OS_WIN)
	_Inst = new AwmProperties_Win();
#elif (AWM_OS==AWM_OS_LINUX)
	_Inst = new AwmProperties_Linux();
#else
#error "ERROR: Select OS"
#endif
}

AwmProperties* AwmProperties::Inst() 
{ 
	return _Inst; 
}

AwmProperties::AwmProperties()
{
	_PROP_BusIfPortMapFilterString = "";
	_PROP_Get_CompEditBusIfPortMap_Tab_LastIndex = 0;
	_InstanceCreateDateTime = QDateTime::currentDateTime();

	QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, AwmConst::Inst()->GetAwmDataRootPath_ini());
	QSettings::setDefaultFormat(QSettings::IniFormat);

	// Set organization and app name to control the filename
	QCoreApplication::setOrganizationName(AwmConst::Inst()->GetOrganizationName());
	QCoreApplication::setApplicationName(AwmConst::Inst()->GetBaseLayOutName());

	// Changed: 13.09.2026 — DefaultLocation is read via Default::ReadDefaultLocationFromIni
	// (user ini, no QSettings fallbacks) inside RebuildProjectDefaultSubtrees.
	this->RebuildProjectDefaultSubtrees();
}

void AwmProperties::RebuildProjectDefaultSubtrees()
{
	const QString userId = AwmConst::Inst()->GetUserID();

	_Project_Default = QSharedPointer<AL_Comm::Props::Project::Default const>(new AL_Comm::Props::Project::Default(/*isRemote*/false, userId));
	_Project_Default_awm = QSharedPointer<AL_Comm::Props::Project::Default_awm const>(new AL_Comm::Props::Project::Default_awm(_Project_Default, false));
	_Project_Default_design = QSharedPointer<AL_Comm::Props::Project::Default_design const>(new AL_Comm::Props::Project::Default_design(_Project_Default));
	_Project_Default_impl = QSharedPointer<AL_Comm::Props::Project::Default_impl const>(new AL_Comm::Props::Project::Default_impl(_Project_Default));
	_Project_Default_sim = QSharedPointer<AL_Comm::Props::Project::Default_sim const>(new AL_Comm::Props::Project::Default_sim(_Project_Default));
	_Project_Default_tool = QSharedPointer<AL_Comm::Props::Project::Default_tool const>(new AL_Comm::Props::Project::Default_tool(_Project_Default));
	// Added: 14.12.2026 — Local flow root for REPO_FLOW.
	_Project_Default_flow = QSharedPointer<AL_Comm::Props::Project::Default_flow const>(new AL_Comm::Props::Project::Default_flow(_Project_Default));
	_Project_Default_doc = QSharedPointer<AL_Comm::Props::Project::Default_doc const>(new AL_Comm::Props::Project::Default_doc(_Project_Default));

	bool isRemote;
#if (AWM_OS == AWM_OS_WIN)
	isRemote = true;
#else
	isRemote = false;
#endif
	_RemoteProject_Default = QSharedPointer<AL_Comm::Props::Project::Default const>(new AL_Comm::Props::Project::Default(isRemote, userId));
	_RemoteProject_Default_awm = QSharedPointer<AL_Comm::Props::Project::Default_awm const>(new AL_Comm::Props::Project::Default_awm(_RemoteProject_Default, true));
	_RemoteProject_Default_design = QSharedPointer<AL_Comm::Props::Project::Default_design const>(new AL_Comm::Props::Project::Default_design(_RemoteProject_Default));
	_RemoteProject_Default_impl = QSharedPointer<AL_Comm::Props::Project::Default_impl const>(new AL_Comm::Props::Project::Default_impl(_RemoteProject_Default));
	_RemoteProject_Default_sim = QSharedPointer<AL_Comm::Props::Project::Default_sim const>(new AL_Comm::Props::Project::Default_sim(_RemoteProject_Default));
	_RemoteProject_Default_tool = QSharedPointer<AL_Comm::Props::Project::Default_tool const>(new AL_Comm::Props::Project::Default_tool(_RemoteProject_Default));
	// Added: 14.12.2026 — Remote flow root for REPO_FLOW.
	_RemoteProject_Default_flow = QSharedPointer<AL_Comm::Props::Project::Default_flow const>(new AL_Comm::Props::Project::Default_flow(_RemoteProject_Default));
	_RemoteProject_Default_doc = QSharedPointer<AL_Comm::Props::Project::Default_doc const>(new AL_Comm::Props::Project::Default_doc(_RemoteProject_Default));
}

//-----
// Function: AwmProperties::ResetRemoteProjectDefaults()
// Date: 27.11.2026
// Rebuilds only the remote project objects. Windows applies remoteProjectRootPath
// in place of REMOTE_PROJECT_ROOT_PATH. Linux keeps the local project path.
//-----
void AwmProperties::ResetRemoteProjectDefaults(const QString& remoteProjectRootPath)
{
	const QString userId = AwmConst::Inst()->GetUserID();

	bool isRemote;
#if (AWM_OS == AWM_OS_WIN)
	isRemote = true;
#else
	isRemote = false;
#endif
	// Changed: 27.11.2026 — Pass the loaded tool_server.remote_server_prject_root_path.
	// An empty path keeps REMOTE_PROJECT_ROOT_PATH on Windows.
	_RemoteProject_Default = QSharedPointer<AL_Comm::Props::Project::Default const>(new AL_Comm::Props::Project::Default(isRemote, userId, remoteProjectRootPath));
	_RemoteProject_Default_awm = QSharedPointer<AL_Comm::Props::Project::Default_awm const>(new AL_Comm::Props::Project::Default_awm(_RemoteProject_Default, true));
	_RemoteProject_Default_design = QSharedPointer<AL_Comm::Props::Project::Default_design const>(new AL_Comm::Props::Project::Default_design(_RemoteProject_Default));
	_RemoteProject_Default_impl = QSharedPointer<AL_Comm::Props::Project::Default_impl const>(new AL_Comm::Props::Project::Default_impl(_RemoteProject_Default));
	_RemoteProject_Default_sim = QSharedPointer<AL_Comm::Props::Project::Default_sim const>(new AL_Comm::Props::Project::Default_sim(_RemoteProject_Default));
	_RemoteProject_Default_tool = QSharedPointer<AL_Comm::Props::Project::Default_tool const>(new AL_Comm::Props::Project::Default_tool(_RemoteProject_Default));
	// Added: 14.12.2026 — Remote flow root for REPO_FLOW.
	_RemoteProject_Default_flow = QSharedPointer<AL_Comm::Props::Project::Default_flow const>(new AL_Comm::Props::Project::Default_flow(_RemoteProject_Default));
	_RemoteProject_Default_doc = QSharedPointer<AL_Comm::Props::Project::Default_doc const>(new AL_Comm::Props::Project::Default_doc(_RemoteProject_Default));
}

QSharedPointer<AL_Comm::Props::Project::Default const> AwmProperties::Project_Default()
{
	return _Project_Default;
}

QSharedPointer<AL_Comm::Props::Project::Default_awm const> AwmProperties::Project_Default_awm()
{
	return _Project_Default_awm;
}

QSharedPointer<AL_Comm::Props::Project::Default_design const> AwmProperties::Project_Default_design()
{
	return _Project_Default_design;
}

QSharedPointer<AL_Comm::Props::Project::Default_impl const> AwmProperties::Project_Default_impl()
{
	return _Project_Default_impl;
}

QSharedPointer<AL_Comm::Props::Project::Default_sim const> AwmProperties::Project_Default_sim()
{
	return _Project_Default_sim;
}

QSharedPointer<AL_Comm::Props::Project::Default_tool const> AwmProperties::Project_Default_tool()
{
	return _Project_Default_tool;
}

//-----
// Function: AwmProperties::Project_Default_flow()
// Date: 14.12.2026
// Returns the local flow root.
//-----
QSharedPointer<AL_Comm::Props::Project::Default_flow const> AwmProperties::Project_Default_flow()
{
	return _Project_Default_flow;
}

QSharedPointer<AL_Comm::Props::Project::Default_doc const> AwmProperties::Project_Default_doc()
{
	return _Project_Default_doc;
}

//-----
// Function: AwmProperties::ProjectCpuType()
// Date: 11.09.2026
// CpuType from current project Origin (Unknown when unset).
//-----
ECpuType AwmProperties::ProjectCpuType() const
{
	return _Project_Default ? _Project_Default->CpuType() : ECpuType::Unknown;
}

//-----
// Function: AwmProperties::ProjectSourceTemplateId()
// Date: 11.09.2026
//-----
QString AwmProperties::ProjectSourceTemplateId() const
{
	return _Project_Default ? _Project_Default->SourceTemplateId() : QString();
}

//-----
// Function: AwmProperties::ProjectOriginKnown()
// Date: 11.09.2026
//-----
bool AwmProperties::ProjectOriginKnown() const
{
	return _Project_Default && _Project_Default->ProjectOrigin().IsKnown();
}

QSharedPointer<AL_Comm::Props::Project::Default const> AwmProperties::RemoteProject_Default()
{
	return _RemoteProject_Default;
}

QSharedPointer<AL_Comm::Props::Project::Default_awm const> AwmProperties::RemoteProject_Default_awm()
{
	return _RemoteProject_Default_awm;
}

QSharedPointer<AL_Comm::Props::Project::Default_design const> AwmProperties::RemoteProject_Default_design()
{
	return _RemoteProject_Default_design;
}

QSharedPointer<AL_Comm::Props::Project::Default_impl const> AwmProperties::RemoteProject_Default_impl()
{
	return _RemoteProject_Default_impl;
}

QSharedPointer<AL_Comm::Props::Project::Default_sim const> AwmProperties::RemoteProject_Default_sim()
{
	return _RemoteProject_Default_sim;
}

QSharedPointer<AL_Comm::Props::Project::Default_tool const> AwmProperties::RemoteProject_Default_tool()
{
	return _RemoteProject_Default_tool;
}

//-----
// Function: AwmProperties::RemoteProject_Default_flow()
// Date: 14.12.2026
// Returns the remote flow root.
//-----
QSharedPointer<AL_Comm::Props::Project::Default_flow const> AwmProperties::RemoteProject_Default_flow()
{
	return _RemoteProject_Default_flow;
}

QSharedPointer<AL_Comm::Props::Project::Default_doc const> AwmProperties::RemoteProject_Default_doc()
{
	return _RemoteProject_Default_doc;
}

QSharedPointer<AL_Comm::Props::Project::Default_awm const> AwmProperties::Project_awm(EProjectVersionType eProjectVersionType, 
	const QString& vendor, 
	const QString& prjPath)
{
	QSharedPointer<AL_Comm::Props::Project::Default const> prjDefault(new AL_Comm::Props::Project::Default(eProjectVersionType, vendor, prjPath));
	QSharedPointer<AL_Comm::Props::Project::Default_awm const> prjDefaultAwm(new AL_Comm::Props::Project::Default_awm(prjDefault, false));

	return prjDefaultAwm;
}

QString AwmProperties::getDir_AMagic()
{
	return AwmConst::Inst()->GetAwmDataRootPath() + "/AMagic";
}

QString AwmProperties::getDir_AMagic_core()
{
	return this->getDir_AMagic() + "/core";
}

QString AwmProperties::getDir_AMagic_core_global()
{
	return this->getDir_AMagic_core() + "/global";
}

QString AwmProperties::getDir_AMagic_core_global_script()
{
	return this->getDir_AMagic_core_global() + "/script";
}

QString AwmProperties::getDir_AMagic_core_global_test()
{
	return this->getDir_AMagic_core_global() + "/test";
}

QString AwmProperties::getDir_AMagic_core_project()
{
	return this->getDir_AMagic_core() + "/project";
}

// Changed: 31.08.2026 — Unknown CPU / invalid Ver return empty path (no Q_ASSERT abort).
QString AwmProperties::getDir_AMagic_core_project(ECpuType cpuType, EProjectVersionType eProjectVersionType)
{
	QString prjName;

	switch (cpuType) {

		case ECpuType::CM3:
		{
			switch (eProjectVersionType)
			{
				case EProjectVersionType::Ver_0:
					prjName = QStringLiteral("template_cm3");
					break;

				case EProjectVersionType::Ver_1:
					prjName = QStringLiteral("template_cm3_v1_1");
					break;

				default:
					// Changed: 31.08.2026 — Invalid Ver for CM3; empty path, no abort.
					return QString();
			}
			break;
		}

		case ECpuType::CM0:
			prjName = QStringLiteral("template_cm0");
			break;

		case ECpuType::RISC_V:
			prjName = QStringLiteral("template_riscv");
			break;

		// Changed: 25.08.2026 — Custom uses empty SoC seed project (Ver1 only).
		// Changed: 22.09.2026 — Custom Ver0/Ver1 folders; seed vendor token stays template_empty.
		case ECpuType::Custom:
		{
			switch (eProjectVersionType)
			{
				case EProjectVersionType::Ver_0:
					prjName = QStringLiteral("template_custom_v0");
					break;

				case EProjectVersionType::Ver_1:
					prjName = QStringLiteral("template_custom_v1");
					break;

				default:
					return QString();
			}
			break;
		}

		case ECpuType::Unknown:
		default:
			// Changed: 31.08.2026 — Return empty path; caller logs and fails without abort.
			return QString();
	}
	return this->getDir_AMagic_core_project() + "/" + prjName;

}
QString AwmProperties::getDir_AMagic_project()
{
	return this->getDir_AMagic() + "/project";
}
QString AwmProperties::getDir_AMagic_project(const QString& prjName)
{
	return this->getDir_AMagic_project() + "/" + prjName;
}
QString AwmProperties::getDir_AMagic_library()
{
	return this->getDir_AMagic() + "/library";
}
QString AwmProperties::getPyName__AMagic_core_global__script__project__create()
{
	return this->getDir_AMagic_core_global_script() + "/project/create.py";
}
 
QString AwmProperties::getPyName__AMagic_core_global__script__global_library__io_gen_xmls()
{
	return this->getDir_AMagic_core_global_script() + "/global_library/io_gen_xmls.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__global_library__ip_gen_xmls()
{
	return this->getDir_AMagic_core_global_script() + "/global_library/ip_gen_xmls.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__global_library__copy_to_project()
{
	return this->getDir_AMagic_core_global_script() + "/global_library/copy_to_project.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__run()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/run.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__compile()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/compile.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__run_testcase()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/simulation_testcase.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__build_and_run_testcase()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/build_and_run_testcase.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__make_testbench()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/make_test_bench.py";
}

QString AwmProperties::getPyName__AMagic_core_global__script__simuation__sync_remoteproject()
{
	return this->getDir_AMagic_core_global_script() + "/simulation/sync_remoteproject.py";
}

QString AwmProperties::getPyName__AMagic_core_global_test_message()
{
	return this->getDir_AMagic_core_global_test() + "/message.py";
}

QString AwmProperties::getDir_GlobalLibrary_Default()
{
	if (_GlobalLibraryDefaultPath.length() == 0)
	{
		_GlobalLibraryDefaultPath = QSettings().value(QStringLiteral(INIPropName_Library_DefaultLocation)).toString();
	}

	return _GlobalLibraryDefaultPath;
}

QString AwmProperties::getDir_GlobalLibrary_Default_vlnv(const VLNV& vlnv)
{
	QString s;

	s = this->getDir_GlobalLibrary_Default() + "/";

	s += vlnv.getVendor() + "/";
	s += vlnv.getLibrary() + "/";
	s += vlnv.getName() + "/";
	s += vlnv.getVersion();

	return s;
}

QStringList AwmProperties::getDir_GlobalLibrary_LocationList()
{
	if (_GlobalLibraryLocationList.count() == 0) {
		_GlobalLibraryLocationList = QSettings().value(QStringLiteral(INIPropName_Library_Locations)).toStringList();
	}
	return _GlobalLibraryLocationList;
}

QStringList AwmProperties::getDir_GlobalLibrary_ActivationList()
{
	if (_GlobalLibraryActivationList.count() == 0) {
		_GlobalLibraryActivationList = QSettings().value(QStringLiteral(INIPropName_Library_ActiveLocations)).toStringList();
	}
	return _GlobalLibraryActivationList;
}

void AwmProperties::setDir_GlobalLibrary_Default(const QString& dir, bool isSendSignal)
{
	if (dir == _GlobalLibraryDefaultPath) {
		//Nothing to do 
	}
	else {
		_GlobalLibraryDefaultPath = dir;
		QSettings().setValue(INIPropName_Library_DefaultLocation, _GlobalLibraryDefaultPath);

		emit this->signalAwmPropGlobalLibraryDefaultChanged(_GlobalLibraryDefaultPath);
	}
}

void AwmProperties::setDir_GlobalLibrary_LocationList(const QStringList& dirlist, bool isSendSignal)
{
	if (dirlist == _GlobalLibraryLocationList) {
		//Nothing to do 
	}
	else {
		_GlobalLibraryLocationList = dirlist;
		QSettings().setValue(INIPropName_Library_Locations, _GlobalLibraryLocationList);

		emit this->signalAwmPropGlobalLibraryLocationListChanged(_GlobalLibraryLocationList);
	}
}

void AwmProperties::setDir_GlobalLibrary_ActivationList(const QStringList& dirlist, bool isSendSignal)
{
	if (dirlist == _GlobalLibraryActivationList) {
		//Nothing to do 
	}
	else {
		_GlobalLibraryActivationList = dirlist;
		QSettings().setValue(INIPropName_Library_ActiveLocations, _GlobalLibraryActivationList);

		emit this->signalAwmPropGlobalLibraryActivationListChanged(_GlobalLibraryActivationList);
	}
}

void AwmProperties::setDir_GlobalLibrary_All(const QString& dir, const QStringList& locationList, const QStringList& activeList, bool isSendSignal)
{
	this->setDir_GlobalLibrary_Default(dir, isSendSignal);
	this->setDir_GlobalLibrary_ActivationList(activeList, isSendSignal);
	this->setDir_GlobalLibrary_LocationList(locationList, isSendSignal);
}

QString AwmProperties::getPyName__Project__script__design__gen_xmls()
{
	//return this->Project_Default_script() + "/design/gen_xmls.py";
	return this->getDir_AMagic_core_global_script() + "/design/gen_xmls.py";
}
QString AwmProperties::getPyName__Project__script__addtop__addtop()
{
	//return this->Project_Default_script() + "/add_top/add_top.py";
	return this->getDir_AMagic_core_global_script() + "/add_top/add_top.py";
}

QString AwmProperties::getPyName__Project__script__putlibrary_putlibrary()
{
	//return this->Project_Default_script() + "/put_library/put_library.py";
	return this->getDir_AMagic_core_global_script() + "/put_library/put_library.py";
}

QString AwmProperties::getPyName__Project__script__simulation_run()
{
	//return this->Project_Default_script() + "/put_library/put_library.py";
	return this->getDir_AMagic_core_global_script() + "/simulation/run.py";
}

QString AwmProperties::PROP_Get_BusIfPortMapFilterString()
{
	return _PROP_BusIfPortMapFilterString;
}

void AwmProperties::PROP_Set_BusIfPortMapFilterString(const QString& filterString)
{
	_PROP_BusIfPortMapFilterString = filterString;
}

int AwmProperties::PROP_Get_CompEditBusIfPortMap_Tab_LastIndex()
{
	return _PROP_Get_CompEditBusIfPortMap_Tab_LastIndex;
}

void AwmProperties::PROP_Set_CompEditBusIfPortMap_Tab_LastIndex(int idx)
{
	_PROP_Get_CompEditBusIfPortMap_Tab_LastIndex = idx;
}