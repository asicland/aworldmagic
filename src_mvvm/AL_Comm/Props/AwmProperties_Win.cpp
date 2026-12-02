#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <Windows.h>
#include <cctype>

#include <AL_Comm/Props/AwmProperties.h>
#include "AwmProperties_Win.hpp"

QString AwmProperties_Win::getGuiHelpDataPathName_QtHelpCollection_QHC()  //Component 
{
	QString s = QCoreApplication::applicationDirPath() + "/AwmHelp.qhc";
	QFileInfo fileInfo(s);
	return fileInfo.absoluteFilePath();
}

QString AwmProperties_Win::getGuiHelpDataPathName_QtCompressHelp_QCH()  //Compres 
{
	QString s = QCoreApplication::applicationDirPath() + "/AwmHelp.qch";
	return s;
}

QString AwmProperties_Win::getAwshExe()
{
	return this->getDir_AMagic_core_global() + "/bin/awsh.bat";
}

QString AwmProperties_Win::getCopyExe()
{
	return AwmConst::Inst()->GetAwmDataRootPath() + "/bin/win/al_cp/al_cp.exe";
}

QString AwmProperties_Win::getCshExe()
{
	return AwmConst::Inst()->GetAwmDataRootPath() + "/bin/win/al_csh/al_csh.exe";
}

QString AwmProperties_Win::getPy3Exe()
{
	//C:\Asicland\github\al_sw_tools\AWorldMagicData\bin\win\Python313
	return AwmConst::Inst()->GetAwmDataRootPath() + "/bin/win/Python38/py-awm.exe";
}
