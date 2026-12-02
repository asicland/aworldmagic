#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/AwmPropertiesDefine.h>

#define _RemoteProjectRoot "/home/awmroot/bin/AWorldMagic/Project"

QString AwmProperties::getDir_Remote_TSMC_DK()
{
	return "/home/awmroot/TSMC_DK";
}

QString AwmProperties::getDir_Remote_AL_DK()
{
	return "/home/awmroot/AL_DK";
}

QString AwmProperties::getDir_RemoteProject(const QString& prjName)
{
#if 1 ///def _DEBUG
	return QStringLiteral(_RemoteProjectRoot)
		+ QStringLiteral(DIR_seperator)
		+ AwmConst::Inst()->GetUserID()
		+ QStringLiteral(DIR_seperator)
		+ prjName;
#else
	return QStringLiteral(_RemoteProjectRoot)
		+ QStringLiteral(DIR_seperator)
		+ this->GetUserID()
		+ '_'
		+ _InstanceCreateDateTime.toString("yyyyMMdd_HHmmsszzz")
		+ QStringLiteral(DIR_seperator)
		+ prjName;
#endif

}

QString AwmProperties::getDir_RemoteProject_awm(EProjectVersionType eProjectVersionType, const QString& vendor, const QString& prjPath)
{
	QString path;

	if (eProjectVersionType == EProjectVersionType::Ver_1) {
		path = QStringLiteral("%1/%2_awm")
			.arg(this->getDir_RemoteProject(prjPath))
			.arg(vendor)
			;
	}
	else {
		path = this->getDir_RemoteProject(prjPath);
	}
	return path;
}

QString AwmProperties::ConvertLocalProjectPathFileNameToRemoteProjectPathFileName(QString localPathFileName)
{
    QString localProjectPath = this->Project_Default()->Dir();
    QString remoteProjectPath = this->RemoteProject_Default()->Dir();

	Q_ASSERT(localPathFileName.startsWith(localProjectPath));
	
    QString remotePathFileName = localPathFileName.replace(localProjectPath, remoteProjectPath);

    return remotePathFileName;
}
