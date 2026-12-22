#include <AL_Comm/BuildOptions.h>
#include <Windows.h>

#include <AL_Comm/AwmConst.h>
#include "AwmConst_Win.hpp"

#ifdef _DEBUG
#define PC_NAME_HTHWNAG0 "AL00284-175"
#define PC_NAME_MATTWOO "AL00139"
#define PC_NAME_V42K018 "DESKTOP-V42K018"
#endif

// Changed: 22.12.2026 — GitHub Release data root is C:/AWorldMagicGitHub so Open Project
// does not start under the missing Commercial path C:/AWorldMagicWin.
static QString s_GetAwmDataRootPath()
{
	QString path;

#ifdef _DEBUG

#ifdef AWM_TEST_RELEASE_MODE_ON_DEBUG
	path = "C:/AWorldMagicWin";
#else
	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	// Convert computerName to uppercase
	for (char* p = computerName; *p; ++p) {
		*p = toupper(*p);
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData"; //hthwang
	}
	else if (strcmp(computerName, PC_NAME_MATTWOO) == 0) {
		path = "C:/AWorldMagic/GitLab/AWorldMagicData"; //mattwoo
	}
	else if (strcmp(computerName, PC_NAME_V42K018) == 0) {
		path = "D:/Asicland/github/AWorldMagicData"; 
	}
	else {
		path = "C:/AWorldMagicWin";
	}
#endif

#else

	path = "C:/AWorldMagicGitHub";

#endif

	return path;
}

static QString s_GetBaseLayOutName()
{
	QString name;

#ifdef _DEBUG

#ifdef AWM_TEST_RELEASE_MODE_ON_DEBUG
	name = "BaseLayOutWin";
#else
	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	// Convert computerName to uppercase
	for (char* p = computerName; *p; ++p) {
		*p = toupper(*p);
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
#ifdef AWM_QML
		name = "BaseLayOutWin_hthwang_qml";
#else
		name = "BaseLayOutWin_hthwang";
#endif
	}
	else if (strcmp(computerName, PC_NAME_MATTWOO) == 0) {
		name = "BaseLayOutWin_mattwoo";
	}
	else if (strcmp(computerName, PC_NAME_V42K018) == 0) {
		name = "BaseLayOutWin_V42K018.ini";
	}
	else {
		name = "BaseLayOutWin";
	}
#endif

#else

	name = "BaseLayOutWin";

#endif

	return name;
}

AwmConst_Win::AwmConst_Win() 
	: AwmConst(::s_GetBaseLayOutName(), ::s_GetAwmDataRootPath(), /*userId*/QSysInfo::machineHostName(), /*machineName*/QSysInfo::machineHostName(), WIN_PLATFORM_NAME)
	, _AlDkPathName(QStringLiteral("/home/awmroot/AL_DK"))
	, _TsmcDkPathName(QStringLiteral("/home/awmroot/TSMC_DK"))
{

}

//-----------------------------------------------------------------------------
// Function: AwmConst_Win::Get_AL_DK_PathName()
// Date: 05.06.2026
//-----------------------------------------------------------------------------
const QString& AwmConst_Win::Get_AL_DK_PathName() const
{
	return _AlDkPathName;
}

//-----------------------------------------------------------------------------
// Function: AwmConst_Win::Get_TSMC_DK_PathName()
// Date: 05.06.2026
//-----------------------------------------------------------------------------
const QString& AwmConst_Win::Get_TSMC_DK_PathName() const
{
	return _TsmcDkPathName;
}

