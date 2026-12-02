#include <AL_Comm/BuildOptions.h>
#include <cstdlib>

#include <AL_Comm/Props/AwmProperties.h>
#include "AwmProperties_Linux.hpp"

#ifdef _DEBUG
#define HOME_PATH_HTHWNAG0 "/home/hthwang"
#define HOME_PATH_MATTWOO "/home/mattwoo"
#define HOME_PATH_TONY "/home/tony"
#endif

QString AwmProperties_Linux::getAwmDataRootPath()
{
	QString path;

#ifdef _DEBUG
	QString homePath = QDir::homePath();

	if (homePath == QString(HOME_PATH_HTHWNAG0))
	{
		path = "/home/hthwang/dev2/gitlab/al_sw_tools/AWorldMagicData";
	}
	else if (homePath == QString(HOME_PATH_MATTWOO))
	{
		path = "/home/mattwoo/Desktop/AWorldMagic/AWM_DEV/GitLab/AWorldMagicData";
	}
	else if (homePath == QString(HOME_PATH_TONY))
	{
		path = "/home/tony/dev_awm/AWorldMagicData";
	}
	else {
		path = QDir::homePath() + "/AWorldMagicCentOS7";
	}

#else
	path = QDir::homePath() + "/AWorldMagicCentOS7";
#endif

	return path;
}

QString AwmProperties_Linux::getBaseLayOutName()
{
	QString name;

#ifdef _DEBUG

	QString homePath = QDir::homePath();

	if (homePath == QString(HOME_PATH_HTHWNAG0))
	{
		name = "BaseLayOutLinux_hthwang";
	}
	else if (homePath == QString(HOME_PATH_TONY))
	{
		name = "BaseLayOutLinux_tony";
	}
	else if (homePath == QString(HOME_PATH_MATTWOO))
	{
		name = "BaseLayOutLinux_mattwoo";
	}
	else {
		name = "BaseLayOut";
	}

#else
	name = "BaseLayOut";
#endif

	return name;
}

QString AwmProperties_Linux::getGuiHelpDataPathName_QtHelpCollection_QHC()  //Component 
{
	QString s = QCoreApplication::applicationDirPath() + "/../../../../src_qt/UI/Help/Kactus2Help-CentOS7.qhc";
	QFileInfo fileInfo(s);
	return fileInfo.absoluteFilePath();
}

QString AwmProperties_Linux::getGuiHelpDataPathName_QtCompressHelp_QCH()  //Compres 
{
	QString s = QCoreApplication::applicationDirPath() + "/../../../../src_qt/UI/Help/Kactus2Help-CentOS7.qch";
	QFileInfo fileInfo(s);
	return fileInfo.absoluteFilePath();
}
	
QString AwmProperties_Linux::getAwshExe()
{
	return this->getDir_AMagic_core_global() + "/bin/awsh.bat";
}

QString AwmProperties_Linux::getCopyExe()
{
	return this->getAwmDataRootPath() + "/bin/win/al_cp/al_cp.exe";
}

QString AwmProperties_Linux::getCshExe()
{
	return this->getAwmDataRootPath() + "/bin/win/al_csh/al_csh.exe";
}

QString AwmProperties_Linux::getPy3Exe()
{
	//return this->getAwmDataRootPath() + "/bin/" + LINUX_PLATFORM_NAME + "/Python38/bin/python3.8";
	return "/home/asicftp/AWorldMagic/bin/python3.8.7.b0/bin/python3.8";
}

