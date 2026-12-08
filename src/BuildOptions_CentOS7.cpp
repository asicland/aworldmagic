#include <AL_Comm/BuildOptions.h>

//#define AWorldMagic_DATA_ROOT_DEFINE  "/home/hthwang/dev2/gitdev/al_sw_tools/AWorldMagic/appdata"

//const char* AWorldMagic_DATA_ROOT = AWorldMagic_DATA_ROOT_DEFINE;
//const char* AWorldMagic_DATA_INI_ROOT = AWorldMagic_DATA_ROOT_DEFINE"/ini";
//const char* AWorldMagic_Organization = "Asicland";
//c/onst char* AWorldMagic_Application_Name = "BaseLayOut";


QString AWorldMagic_Organization_Name()
{
	return "Asicland";
}

QString AWorldMagic_BaseLayOut_Name()
{
	QString name;

#ifdef _DEBUG

	QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);

	if (homeDir == "/home/hthwang") {
		name = "BaseLayOutCentOS_hthwang";
	}
	else {
		name = "BaseLayOut";
	}

#else

	name = "BaseLayOut";

#endif

	return name;
}

QString AWorldMagic_Ini_Path()
{
	QString name;

#ifdef _DEBUG

	QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
	if (homeDir == "/home/hthwang") {

		name = "/home/hthwang/dev2/gitlab/al_sw_tools/AWorldMagicData/ini";
	}
	else {
		name = homeDir + "/AWorldMagicData/ini";
	}

#else

	QString homeDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
	name =  homeDir + "/AWorldMagicData/ini";

#endif

	return name;
}


QString AWorldMagic_Python3_Path()
{
	return "/home/asicftp/AWorldMagic/bin/python3.8.7.b0/bin/python3.8";
}


