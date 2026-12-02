#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/Project/Default.h>
#include "Define.h"

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			namespace
			{
				// User-scope app ini only; Linux Qt5 fallbacks can restore a closed DefaultLocation. Added: 13.09.2026
				void BindAwmUserIni(QSettings& settings)
				{
					settings.setFallbacksEnabled(false);
				}
			}

			//-----
			// Function: Default::ReadDefaultLocationFromIni()
			// Date: 13.09.2026
			// Read Project/DefaultLocation from the app user ini (no system-scope fallback).
			//-----
			QString Default::ReadDefaultLocationFromIni()
			{
				QSettings settings;
				BindAwmUserIni(settings);
				return settings.value(QStringLiteral(INIPropName_Project_DefaultLocation)).toString();
			}

			//-----
			// Function: Default::WriteDefaultLocationToIni()
			// Date: 13.09.2026
			// Write Project/DefaultLocation and sync so Close Project survives Linux process exit.
			//-----
			void Default::WriteDefaultLocationToIni(const QString& prjPath)
			{
				QSettings settings;
				BindAwmUserIni(settings);
				settings.setValue(QStringLiteral(INIPropName_Project_DefaultLocation), prjPath);
				settings.sync();
			}

			//-----
			// Function: Default::Default(bool, QString, const QString&)
			// Changed: 27.11.2026 — When isRemote, a non-empty remoteProjectRootPath replaces
			// REMOTE_PROJECT_ROOT_PATH. An empty path keeps the macro. userId and project name stay.
			//-----
			Default::Default(bool isRemote, QString userId, const QString& remoteProjectRootPath)
			{
				// Changed: 13.09.2026 — User-ini read only so a closed (empty) DefaultLocation
				// is not restored from QSettings system-scope fallbacks on Linux.
				QString curPathName = ReadDefaultLocationFromIni();
				QPair<EProjectVersionType, QString> pair = this->ProjectCheck(curPathName);

				// Changed: 26.11.2026 — Ver1 needs only a unique *_awm; missing *_impl/*_sim/*_tool
				// no longer clears DefaultLocation.
				// Changed: 09.09.2026 — Invalid Ver1-looking layout (no designs/, no unique
				// *_awm) must not keep DefaultLocation or abort startup.
				// Example: broken Ver0 create that nested under template_cm0/.
				if (!curPathName.isEmpty()
					&& QDir(curPathName).exists()
					&& !QDir(curPathName + QStringLiteral("/" DIR_Project_designs)).exists()
					&& pair.second.isEmpty())
				{
					qWarning().noquote()
						<< QStringLiteral("Invalid project layout (cleared DefaultLocation): %1")
							.arg(curPathName);
					WriteDefaultLocationToIni(QString());
					curPathName.clear();
					pair = qMakePair(EProjectVersionType::Ver_0, QString());
				}
				// Changed: 09.09.2026 — Stale INI path whose folder is gone: clear DefaultLocation.
				else if (!curPathName.isEmpty() && !QDir(curPathName).exists())
				{
					qWarning().noquote()
						<< QStringLiteral("Project DefaultLocation missing (cleared): %1")
							.arg(curPathName);
					WriteDefaultLocationToIni(QString());
					curPathName.clear();
					pair = qMakePair(EProjectVersionType::Ver_0, QString());
				}

				_PrjName = QDir(curPathName).dirName();

				if (isRemote) {
					// Changed: 27.11.2026 — A non-empty remoteProjectRootPath replaces only
					// REMOTE_PROJECT_ROOT_PATH. userId and the project folder name stay.
					const QString remoteRoot = remoteProjectRootPath.isEmpty()
						? QStringLiteral(REMOTE_PROJECT_ROOT_PATH)
						: remoteProjectRootPath;
					_CurPathName = QStringLiteral("%1/%2/%3")
						.arg(remoteRoot)
						.arg(userId)
						.arg(_PrjName);
				}
				else {
					_CurPathName = curPathName;
				}
				
				_eProjectVersionType = pair.first;
				_Vendor = pair.second;
				// Changed: 11.09.2026 — Load create provenance from local project root (not remote path).
				_Origin = Origin::ReadWithFallback(curPathName);
			}

			Default::Default(EProjectVersionType eProjectVersionType,
				const QString& vendor,
				const QString& prjPath)
				: _CurPathName(prjPath)
				, _eProjectVersionType(eProjectVersionType)
				, _Vendor(vendor)
				, _Origin(Origin::ReadWithFallback(prjPath))
			{

			}

			//-----
			// Function: Default::Default(const Default&, const QString&)
			// Date: 28.11.2026
			// Copies version, vendor, project name, and Origin. Dir() is dir.
			// Does not read awm.project.json from dir.
			//-----
			Default::Default(const Default& source, const QString& dir)
				: _CurPathName(dir)
				, _eProjectVersionType(source._eProjectVersionType)
				, _Vendor(source._Vendor)
				, _PrjName(source._PrjName)
				, _Origin(source._Origin)
			{
			}

			const QString& Default::Dir() const
			{
				return _CurPathName;
			}

			EProjectVersionType Default::eProjectVersionType() const
			{
				return _eProjectVersionType;
			}

			const QString& Default::Vendor() const
			{
				return _Vendor;
			}

			const QString& Default::PrjName() const
			{
				return _PrjName;
			}

			//-----
			// Function: Default::ProjectOrigin()
			// Date: 11.09.2026
			//-----
			const Origin& Default::ProjectOrigin() const
			{
				return _Origin;
			}

			//-----
			// Function: Default::CpuType()
			// Date: 11.09.2026
			//-----
			ECpuType Default::CpuType() const
			{
				return _Origin.CpuType();
			}

			//-----
			// Function: Default::SourceTemplateId()
			// Date: 11.09.2026
			//-----
			QString Default::SourceTemplateId() const
			{
				return _Origin.SourceTemplateId();
			}

			//-----
			// Function: Default::ProjectCheck()
			// Changed: 26.11.2026 — Ver1 needs only a unique existing *_awm. Matching
			// *_impl / *_sim / *_tool may be absent.
			// Changed: 09.09.2026 — Do not Q_ASSERT on broken Ver1 layout; return empty vendor
			// so Default ctor can clear DefaultLocation and the app can start.
			//-----
			QPair<EProjectVersionType, QString> Default::ProjectCheck(const QString& currentProjectDir)
			{
				// Changed: 09.09.2026 — Always initialize (empty / missing path used to leave garbage).
				EProjectVersionType eProjectVersionType = EProjectVersionType::Ver_0;
				QString currentProjectVendorName;

				if (currentProjectDir.length() > 0) {

					QDir d0(currentProjectDir);
					if (d0.exists()) {

						QString designPath = currentProjectDir + "/" + DIR_Project_designs;
						QDir d(designPath);
						if (d.exists()) {
							eProjectVersionType = EProjectVersionType::Ver_0;
							currentProjectVendorName = "";
						}
						else {
							eProjectVersionType = EProjectVersionType::Ver_1;

							const QDir projectRoot(currentProjectDir);
							const QStringList subdirs = projectRoot.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::NoSort);
							const QString sufAwM = QStringLiteral("_" PROJECT_V1_SUBDIR_AWM);
							auto vendorForSuffix = [&subdirs](const QString& suffix) -> QString {
								QString v;
								for (const QString& name : subdirs) {
									if (name.endsWith(suffix) && name.length() > suffix.length()) {
										// Changed: 09.09.2026 — Ambiguous duplicate suffix → invalid (empty).
										if (!v.isEmpty()) {
											return QString();
										}
										v = name.left(name.length() - suffix.length());
									}
								}
								return v;
								};
							const QString vAwM = vendorForSuffix(sufAwM);

							// Changed: 26.11.2026 — Only a unique *_awm is required for Ver1.
							// Changed: 09.09.2026 — Soft-fail instead of Q_ASSERT (startup / create-done).
							const bool layoutOk =
								!vAwM.isEmpty()
								&& QDir(projectRoot.filePath(vAwM + sufAwM)).exists();

							if (layoutOk) {
								ALOGD(QStringLiteral("Ver_1 project layout vendor: ") << vAwM);
								currentProjectVendorName = vAwM;
							}
							else {
								qWarning().noquote()
									<< QStringLiteral(
										"Invalid Ver1 project layout under %1 "
										"(need a unique *_awm; vAwM=%2)")
										.arg(currentProjectDir, vAwM);
								eProjectVersionType = EProjectVersionType::Ver_0;
								currentProjectVendorName.clear();
							}
						}
					}
				}

				return qMakePair(eProjectVersionType, currentProjectVendorName);
			}

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
