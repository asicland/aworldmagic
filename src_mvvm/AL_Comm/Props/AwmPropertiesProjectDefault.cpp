#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Props/AwmPropertiesDefine.h>

//QString AwmProperties::Project_Default()
//{
//	if (_currentProjectDir.length() == 0) {
//		_currentProjectDir = QSettings().value(QStringLiteral(INIPropName_Project_DefaultLocation)).toString();
//		this->ProjectCheck();
//	}
//	return _currentProjectDir;
//}
//
//QString AwmProperties::Project_Default_awm() {
//
//	QString path;
//	if (_eProjectVersionType == EProjectVersionType::Ver_1) {
//		path = this->Project_Default()->Dir() + QStringLiteral("/%1_" PROJECT_V1_SUBDIR_AWM).arg(_currentProjectVendorName);
//	}
//	else {
//		path = this->Project_Default()->Dir();
//	}
//
//	return path;
//}

QStringList AwmProperties::getDir_Project_ActivationList()
{
	if (_ProjectActiveLocationList.count() == 0) {
		_ProjectActiveLocationList = QSettings().value(QStringLiteral(INIPropName_Project_ActiveLocations)).toStringList();
	}
	return _ProjectActiveLocationList;
}
QStringList AwmProperties::getDir_Project_LocationList()
{
	if (_ProjectLocationList.count() == 0) {
		_ProjectLocationList = QSettings().value(QStringLiteral(INIPropName_Project_Locations)).toStringList();
	}
	return _ProjectLocationList;
}

void AwmProperties::clearDir_Project_Default(bool isSendSignal)
{
	this->setDir_Project_Default("", isSendSignal);
}

void AwmProperties::setDir_Project_Default(const QString& prjPath, bool isSendSignal)
{
	if (_Project_Default->Dir() != prjPath) {
		
		// Changed: 13.09.2026 — User-ini write + sync so Close Project stays closed on Linux Qt5.
		AL_Comm::Props::Project::Default::WriteDefaultLocationToIni(prjPath);

		this->RebuildProjectDefaultSubtrees();

		if (isSendSignal) {
			emit signalAwmPropProjectDefaultChanged(prjPath);
		}
	}
}

void AwmProperties::setDir_Project_LocationList(const QStringList& sl, bool isSendSignal)
{
	if (_ProjectLocationList != sl) {
		_ProjectLocationList = sl;
		QSettings().setValue(INIPropName_Project_Locations, sl);
		if (isSendSignal) {
			emit this->signalAwmPropProjectLocationListChanged(_ProjectLocationList);
		}
	}
}

void AwmProperties::setDir_Project_ActivationList(const QStringList& sl, bool isSendSignal)
{
	if (_ProjectActiveLocationList != sl) {
		_ProjectActiveLocationList = sl;
		QSettings().setValue(INIPropName_Project_ActiveLocations, sl);
		if (isSendSignal) {
			emit this->signalAwmPropProjectActivationListChanged(_ProjectActiveLocationList);
		}
	}
}

void AwmProperties::setDir_Project_All(const QString& dir, const QStringList& locationList, const QStringList& activeList, bool isSendSignal)
{
	this->setDir_Project_Default(dir, isSendSignal);
	this->setDir_Project_ActivationList(activeList, isSendSignal);
	this->setDir_Project_LocationList(locationList, isSendSignal);
}

void AwmProperties::setDir_Project_All(const QString& dir, const QString& location, const QString& active, bool isSendSignal)
{
	QStringList activeList(active);
	QStringList locationList(location);

	this->setDir_Project_Default(dir, isSendSignal);
	this->setDir_Project_ActivationList(activeList, isSendSignal);
	this->setDir_Project_LocationList(locationList, isSendSignal);
}

