#include <AL_Comm/BuildOptions.h>
#include <Windows.h>

//#define AWorldMagic_DATA_ROOT_DEFINE "C:/AsicLand/gitdev/al_sw_tools/AWorldMagic/appdata"
//const char* AWorldMagic_DATA_ROOT = AWorldMagic_DATA_ROOT_DEFINE;
//const char* AWorldMagic_DATA_INI_ROOT = AWorldMagic_DATA_ROOT_DEFINE"/ini";
//const char* AWorldMagic_Organization = "Asicland";
//const char* AWorldMagic_Application_Name = "BaseLayOutWin";
//#define AWorldMagic_Application_Name "BaseLayOut"

#ifdef _DEBUG
#define PC_NAME_HTHWNAG0 "AL00284"
#define PC_NAME_HTHWNAG1 "DESKTOP-V42K018"
#define PC_NAME_HTHWANG2 "DESKTOP-V7O3CF1"

#endif

QString AWorldMagic_Organization_Name()
{
	return "Asicland";
}

QString AWorldMagic_BaseLayOut_Name()
{
	QString name;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		name = "BaseLayOutWin_V42K018"; //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		name = "BaseLayOutWin_FEAU71A"; //hthwang,PC0
	}
	else {
		name = "BaseLayOutWin";
	}

#else

	name = "BaseLayOutWin";

#endif

	return name;

}

QString AWorldMagic_Ini_Path()
{
	QString appDataUserPath;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		appDataUserPath = "D:/Asicland/github/AWorldMagicData/ini";  //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		appDataUserPath = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/ini"; //hthwang,PC0
	}
	else {
		appDataUserPath = "C:/AWorldMagicWin/ini";
	}

#else

	appDataUserPath = "C:/AWorldMagicGitHub/ini";

#endif
	
	return appDataUserPath;
}

QString AWorldMagic_Python2_Path()
{
	QString path;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		path = "D:/Asicland/github/AWorldMagicData/bin/win/Python27/python.exe";  //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/bin/win/Python27/python.exe"; //hthwang,PC0
	}
	else {
		path = "C:/AWorldMagicWin/Python27/python.exe";
	}

#else

	path = "C:/AWorldMagicGitHub/Python27/python.exe";

#endif

	return path;
}

QString AWorldMagic_Python3_Path()
{
	QString path;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		path = "D:/Asicland/github/AWorldMagicData/bin/win/Python313/python.exe";  //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/bin/win/Python313/python.exe"; //hthwang,PC0
	}
	else {
		path = "C:/AWorldMagicWin/Python313/python.exe";
	}

#else

	path = "C:/AWorldMagicGitHub/Python313/python.exe";

#endif

	return path;
}

QString AWorldMagic_CSH_Path()
{
	QString path;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		path = "D:/Asicland/github/AWorldMagicData/bin/win/al_csh/al_csh.exe"; //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/bin/win/al_csh/al_csh.exe"; //hthwang,PC0
	}
	else {
		path = "C:/AWorldMagicWin/bin/al_csh/al_csh.exe";
	}

#else

	path = "C:/AWorldMagicGitHub/bin/al_csh/al_csh.exe";

#endif

	return path;

}

QString AWorldMagic_CopyApp_Path()
{
	QString path;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		path = "D:/Asicland/github/AWorldMagicData/bin/win/al_cp/al_cp.exe"; //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/bin/win/al_cp/al_cp.exe"; //hthwang,PC0
	}
	else {
		path = "C:/AWorldMagicWin/bin/al_cp/al_cp.exe";
	}

#else

	path = "C:/AWorldMagicGitHub/bin/al_cp/al_cp.exe";

#endif

	return path;
}

QString AWorldMagic_Global_Awsh_Path()
{
	QString path;

#ifdef _DEBUG

	// Get Windows computer name
	char computerName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD size = sizeof(computerName);
	if (GetComputerNameA(computerName, &size)) {
		//QString computerNameStr = QString::fromLocal8Bit(computerName);
		//qDebug() << "Computer Name:" << computerNameStr;
	}

	if (strcmp(computerName, PC_NAME_HTHWNAG1) == 0) {
		path = "D:/Asicland/github/AWorldMagicData/AMagic/core/global/bin/awsh.bat"; //hthwang,PC1
	}
	else if (strcmp(computerName, PC_NAME_HTHWNAG0) == 0) {
		path = "C:/AsicLand/gitlab/al_sw_tools/AWorldMagicData/bin/win/al_cp/al_cp.exe"; //hthwang,PC0
	}
	else {
		path = "C:/AWorldMagicWin/bin/al_cp/al_cp.exe";
	}

#else

	path = "C:/AWorldMagicGitHub/bin/al_cp/al_cp.exe";

#endif

	return path;
}

QString AWorldMagic_Local_Awsh_Path()
{
	return "./bin/awsh.bat";
}

