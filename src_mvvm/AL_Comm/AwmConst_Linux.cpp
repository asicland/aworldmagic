#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmConst.h>

#include "AwmConst_Linux.hpp"

#include <pwd.h>
#include <unistd.h>

static QString s_GetUserId()
{
	const QByteArray user = qgetenv("USER");
	if (!user.isEmpty()) {
		return QString::fromLocal8Bit(user);
	}

	const QByteArray logname = qgetenv("LOGNAME");
	if (!logname.isEmpty()) {
		return QString::fromLocal8Bit(logname);
	}

	if (struct passwd* pw = getpwuid(getuid()); pw != nullptr && pw->pw_name != nullptr) {
		return QString::fromLocal8Bit(pw->pw_name);
	}

	const QString homePath = QDir::homePath();
	if (!homePath.isEmpty()) {
		return QFileInfo(homePath).fileName();
	}

	return QString();
}

#ifdef _DEBUG
#define HOME_PATH_HTHWNAG0 "/home/hthwang"
#define HOME_PATH_MATTWOO "/home/mattwoo"
#define HOME_PATH_TONY "/home/tony"
#define HOME_PATH_AWMROOT "/home/awmroot"
#endif

static QString s_GetAwmDataRootPath()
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
	else if (homePath == QString(HOME_PATH_AWMROOT))
	{
		path = "/home/awmroot/dev2/gitlab/al_sw_tools/AWorldMagicData";
	}
	else {
		path = QDir::homePath() + "/AWorldMagicCentOS7";
	}

#else
	path = QDir::homePath() + "/AWorldMagic";
#endif

	return path;
}

static QString s_GetBaseLayOutName()
{
	QString name;

#ifdef _DEBUG
	QString homePath = QDir::homePath();

	if (homePath == QString(HOME_PATH_HTHWNAG0))
	{
		name = "BaseLayOutLinux_hthwang";
	}
	else if (homePath == QString(HOME_PATH_MATTWOO))
	{
		name = "BaseLayOutLinux_mattwoo";
	}
	else if (homePath == QString(HOME_PATH_TONY))
	{
		name = "BaseLayOutLinux_tony";
	}
	else if (homePath == QString(HOME_PATH_AWMROOT))
	{
		name = "BaseLayOutLinux_awmroot";
	}
	else {
		name = "BaseLayOut";
	}

#else
	name = "BaseLayOut";
#endif

	return name;
}

static QString s_GetMachineHostName()
{
	return QSysInfo::machineHostName();
}

static QString s_GetLinuxAlDkPathName(const QString& machineName)
{
	if (machineName == QStringLiteral("soc_awm")) {
		return QStringLiteral("/home/awmroot/AL_DK");
	}
	return QStringLiteral("/soc_home/soc_data2/AWorldMagic/AL_DK");
}

static QString s_GetLinuxTsmcDkPathName(const QString& machineName)
{
	if (machineName == QStringLiteral("soc_awm")) {
		return QStringLiteral("/home/awmroot/TSMC_DK");
	}
	return QStringLiteral("/home/TSMC_DK");
}

AwmConst_Linux::AwmConst_Linux()
	: AwmConst(::s_GetBaseLayOutName(), ::s_GetAwmDataRootPath(), ::s_GetUserId(), ::s_GetMachineHostName(), LINUX_PLATFORM_NAME)
	, _AlDkPathName(::s_GetLinuxAlDkPathName(::s_GetMachineHostName()))
	, _TsmcDkPathName(::s_GetLinuxTsmcDkPathName(::s_GetMachineHostName()))
{

}

//-----------------------------------------------------------------------------
// Function: AwmConst_Linux::Get_AL_DK_PathName()
// Date: 05.06.2026
//-----------------------------------------------------------------------------
const QString& AwmConst_Linux::Get_AL_DK_PathName() const
{
	return _AlDkPathName;
}

//-----------------------------------------------------------------------------
// Function: AwmConst_Linux::Get_TSMC_DK_PathName()
// Date: 05.06.2026
//-----------------------------------------------------------------------------
const QString& AwmConst_Linux::Get_TSMC_DK_PathName() const
{
	return _TsmcDkPathName;
}

