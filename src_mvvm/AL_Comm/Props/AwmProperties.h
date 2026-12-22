#pragma once

#include <AL_Comm/BuildOptionsH.h>
#include <AL_Comm/VLNV.h>

#include <AL_Comm/Props/Project/Default_awm.h>
#include <AL_Comm/Props/Project/Default_doc.h>
#include <AL_Comm/Props/Project/Default_design.h>
#include <AL_Comm/Props/Project/Default_impl.h>
#include <AL_Comm/Props/Project/Default_sim.h>
#include <AL_Comm/Props/Project/Default_tool.h>
#include <AL_Comm/Props/Project/Default_flow.h>

class AL_COMM_EXPORT AwmProperties : public QObject {

	Q_OBJECT

public:
	static void CreateInst();
	static AwmProperties* Inst();

private:
	QStringList _ProjectLocationList;
	QStringList _ProjectActiveLocationList;

	QString _GlobalLibraryDefaultPath;
	QStringList _GlobalLibraryLocationList;
	QStringList _GlobalLibraryActivationList;

	QString _PROP_BusIfPortMapFilterString;
	int _PROP_Get_CompEditBusIfPortMap_Tab_LastIndex;

	QDateTime _InstanceCreateDateTime;
	

	QSharedPointer<AL_Comm::Props::Project::Default const> _Project_Default;
	QSharedPointer<AL_Comm::Props::Project::Default_awm const> _Project_Default_awm;
	QSharedPointer<AL_Comm::Props::Project::Default_design const> _Project_Default_design;
	QSharedPointer<AL_Comm::Props::Project::Default_impl const> _Project_Default_impl;
	QSharedPointer<AL_Comm::Props::Project::Default_sim const> _Project_Default_sim;
	QSharedPointer<AL_Comm::Props::Project::Default_tool const> _Project_Default_tool;
	//! Local flow root. Added: 14.12.2026
	QSharedPointer<AL_Comm::Props::Project::Default_flow const> _Project_Default_flow;
	QSharedPointer<AL_Comm::Props::Project::Default_doc const> _Project_Default_doc;


	QSharedPointer<AL_Comm::Props::Project::Default const> _RemoteProject_Default;
	QSharedPointer<AL_Comm::Props::Project::Default_awm const> _RemoteProject_Default_awm;
	QSharedPointer<AL_Comm::Props::Project::Default_design const> _RemoteProject_Default_design;
	QSharedPointer<AL_Comm::Props::Project::Default_impl const> _RemoteProject_Default_impl;
	QSharedPointer<AL_Comm::Props::Project::Default_sim const> _RemoteProject_Default_sim;
	QSharedPointer<AL_Comm::Props::Project::Default_tool const> _RemoteProject_Default_tool;
	//! Remote flow root. Added: 14.12.2026
	QSharedPointer<AL_Comm::Props::Project::Default_flow const> _RemoteProject_Default_flow;
	QSharedPointer<AL_Comm::Props::Project::Default_doc const> _RemoteProject_Default_doc;

	void RebuildProjectDefaultSubtrees();

public:
	AwmProperties();

	//////////////////////////////////////////////
	//System
	virtual QString getGuiHelpDataPathName_QtHelpCollection_QHC() = 0;  //Component 
	virtual QString getGuiHelpDataPathName_QtCompressHelp_QCH() = 0;  //Compres 
		
	QSharedPointer<AL_Comm::Props::Project::Default const> Project_Default();
	QSharedPointer<AL_Comm::Props::Project::Default_awm const> Project_Default_awm();
	QSharedPointer<AL_Comm::Props::Project::Default_design const> Project_Default_design();
	QSharedPointer<AL_Comm::Props::Project::Default_impl const> Project_Default_impl();
	QSharedPointer<AL_Comm::Props::Project::Default_sim const> Project_Default_sim();
	QSharedPointer<AL_Comm::Props::Project::Default_tool const> Project_Default_tool();
	/*!
	 * Local flow root.
	 * Added: 14.12.2026
	 *
	 * @return Local Default_flow. Rebuilt when the project path changes.
	 */
	QSharedPointer<AL_Comm::Props::Project::Default_flow const> Project_Default_flow();
	QSharedPointer<AL_Comm::Props::Project::Default_doc const> Project_Default_doc();

	QSharedPointer<AL_Comm::Props::Project::Default const> RemoteProject_Default();
	QSharedPointer<AL_Comm::Props::Project::Default_awm const> RemoteProject_Default_awm();
	QSharedPointer<AL_Comm::Props::Project::Default_design const> RemoteProject_Default_design();
	QSharedPointer<AL_Comm::Props::Project::Default_impl const> RemoteProject_Default_impl();
	QSharedPointer<AL_Comm::Props::Project::Default_sim const> RemoteProject_Default_sim();
	QSharedPointer<AL_Comm::Props::Project::Default_tool const> RemoteProject_Default_tool();
	/*!
	 * Remote flow root.
	 * Added: 14.12.2026
	 *
	 * @return Remote Default_flow.
	 */
	QSharedPointer<AL_Comm::Props::Project::Default_flow const> RemoteProject_Default_flow();
	QSharedPointer<AL_Comm::Props::Project::Default_doc const> RemoteProject_Default_doc();

	/*!
	 * Rebuild the remote project roots from a loaded tool-server project root.
	 * Added: 27.11.2026
	 *
	 * Windows uses remoteProjectRootPath when it is non-empty, otherwise
	 * REMOTE_PROJECT_ROOT_PATH. Linux keeps the local project path.
	 * Local project objects are left unchanged.
	 *
	 * @param [in] remoteProjectRootPath tool_server.remote_server_prject_root_path.
	 *        Empty keeps the compile-time remote root on Windows.
	 */
	void ResetRemoteProjectDefaults(const QString& remoteProjectRootPath);

	QSharedPointer<AL_Comm::Props::Project::Default_awm const> Project_awm(EProjectVersionType eProjectVersionType, const QString& vendor, const QString& prjPath);

	//////////////////////////////////////////////
	//AMagic Dir

	QString getDir_AMagic();
	QString getDir_AMagic_core();
	QString getDir_AMagic_core_global();
	QString getDir_AMagic_core_global_script();
	QString getDir_AMagic_core_global_test();
	QString getDir_AMagic_core_project();
	QString getDir_AMagic_core_project(ECpuType cpuType, EProjectVersionType eProjectVersionType);
	QString getDir_AMagic_project();
	QString getDir_AMagic_project(const QString& prjName);
	QString getDir_AMagic_library();
	

	//////////////////////////////////////////////
	//Global Libraray
	QString getDir_GlobalLibrary_Default();
	QString getDir_GlobalLibrary_Default_vlnv(const VLNV& vlnv);
	QStringList getDir_GlobalLibrary_LocationList();
	QStringList getDir_GlobalLibrary_ActivationList();
	
	void setDir_GlobalLibrary_Default(const QString& dir, bool isSendSignal = true);
	void setDir_GlobalLibrary_LocationList(const QStringList& dirlist, bool isSendSignal = true);
	void setDir_GlobalLibrary_ActivationList(const QStringList& dirlist, bool isSendSignal = true);
	void setDir_GlobalLibrary_All(const QString& dir, const QStringList& locationList, const QStringList& activeList, bool isSendSignal=true);

	/**********************************************************************************************************************/
	/*                                                                                                                    */
	/*  Project                                                                                                           */
	/*                                                                                                                    */
	/**********************************************************************************************************************/
	QStringList getDir_Project_LocationList();
	QStringList getDir_Project_ActivationList();
	void setDir_Project_Default(const QString& prjPath, bool isSendSignal = true);
	void clearDir_Project_Default(bool isSendSignal = true);
	void setDir_Project_LocationList(const QStringList& sl, bool isSendSignal = true);
	void setDir_Project_ActivationList(const QStringList& sl, bool isSendSignal = true);
	void setDir_Project_All(const QString& dir, const QStringList& locationList, const QStringList& activeList, bool isSendSignal = true);
	void setDir_Project_All(const QString& dir, const QString& location, const QString& active, bool isSendSignal = true);

	/*!
	 * CpuType from current project Origin (Unknown when unset).
	 * Added: 11.09.2026
	 */
	ECpuType ProjectCpuType() const;

	/*!
	 * sourceTemplateId from current project Origin (empty when unknown).
	 * Added: 11.09.2026
	 */
	QString ProjectSourceTemplateId() const;

	/*!
	 * True when awm.project.json provenance is known for the current project.
	 * Added: 11.09.2026
	 */
	bool ProjectOriginKnown() const;

	//////////////////////////////////////////////////////////////////////////////
	//Current Default Project

	//////////////////////////////////////////////////////////////////////////////
	//Current Remote Project

	QString getDir_Remote_TSMC_DK();
	QString getDir_Remote_AL_DK();

	QString getDir_RemoteProject(const QString& prjName);
	QString getDir_RemoteProject_awm(EProjectVersionType eProjectVersionType, const QString& vendor, const QString& prjPath);
	
	QString ConvertLocalProjectPathFileNameToRemoteProjectPathFileName(QString localPathFileName);

	//////////////////////////////////////////////
	//Binary
	virtual QString getAwshExe() = 0;
	virtual QString getCopyExe() = 0;
	virtual QString getCshExe() = 0;
	virtual QString getPy3Exe() = 0;

	//////////////////////////////////////////////
	//Python
	virtual QString getPyName__AMagic_core_global__script__project__create();
	virtual QString getPyName__AMagic_core_global__script__global_library__io_gen_xmls();
	virtual QString getPyName__AMagic_core_global__script__global_library__ip_gen_xmls();
	virtual QString getPyName__AMagic_core_global__script__global_library__copy_to_project();
	virtual QString getPyName__AMagic_core_global__script__simuation__run();
	virtual QString getPyName__AMagic_core_global__script__simuation__compile();
	virtual QString getPyName__AMagic_core_global__script__simuation__run_testcase();
	virtual QString getPyName__AMagic_core_global__script__simuation__make_testbench();
	virtual QString getPyName__AMagic_core_global__script__simuation__sync_remoteproject();
	virtual QString getPyName__AMagic_core_global__script__simuation__build_and_run_testcase();

	virtual QString getPyName__AMagic_core_global_test_message();

	virtual QString getPyName__Project__script__design__gen_xmls();
	virtual QString getPyName__Project__script__addtop__addtop();
	virtual QString getPyName__Project__script__putlibrary_putlibrary();
	virtual QString getPyName__Project__script__simulation_run();

	///////////////////////////////////////////////////
	//UI Property
	////////////////////////////////////////////////////////

	//ComponentEditor/BusInferface/PortMap
	QString PROP_Get_BusIfPortMapFilterString();
	void PROP_Set_BusIfPortMapFilterString(const QString& filterString);

	int PROP_Get_CompEditBusIfPortMap_Tab_LastIndex();
	void PROP_Set_CompEditBusIfPortMap_Tab_LastIndex(int idx);

signals:
	void signalAwmPropGlobalLibraryDefaultChanged(const QString& newPath);
	void signalAwmPropGlobalLibraryLocationListChanged(const QStringList& newList);
	void signalAwmPropGlobalLibraryActivationListChanged(const QStringList& newList);

	void signalAwmPropProjectDefaultChanged(const QString& prjPath);
	void signalAwmPropProjectDefaultCleared();
	void signalAwmPropProjectLocationListChanged(const QStringList& newList);
	void signalAwmPropProjectActivationListChanged(const QStringList& newList);

};
