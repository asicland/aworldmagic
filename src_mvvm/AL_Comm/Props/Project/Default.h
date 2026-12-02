#pragma once

#include <AL_Comm/Props/Project/Base_prj.h>
#include <AL_Comm/Props/Project/Origin.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default : public Base
			{
			private:
				QString _CurPathName;
				EProjectVersionType _eProjectVersionType;
				QString _Vendor;
				QString _PrjName;
				//! Template/create provenance loaded from awm.project.json (or awm.conf fallback). Added: 11.09.2026
				Origin _Origin;

			public:
				// Changed: 27.11.2026 — Optional remoteProjectRootPath replaces REMOTE_PROJECT_ROOT_PATH
				// when isRemote is true and the path is non-empty. An empty path keeps the macro.
				// Changed: 09.09.2026 — Clears DefaultLocation when ProjectCheck finds invalid layout.
				// Changed: 13.09.2026 — Reads DefaultLocation with user-ini only (no QSettings fallbacks).
				Default(bool isRemote, QString userId, const QString& remoteProjectRootPath = QString());
				Default(EProjectVersionType eProjectVersionType,
					const QString& vendor,
					const QString& prjPath);

				/*!
				 * Copy project identity and replace only the directory.
				 * Added: 28.11.2026
				 *
				 * Version, vendor, project name, and Origin stay with the source.
				 * Dir() becomes dir. awm.project.json is not read again.
				 *
				 * @param [in] source Project whose identity is copied.
				 * @param [in] dir Directory that replaces source.Dir().
				 */
				Default(const Default& source, const QString& dir);

				/*!
				 * Persist Project/DefaultLocation to the app user ini and flush to disk.
				 * Added: 13.09.2026
				 *
				 * Disables QSettings system-scope fallbacks and calls sync() so Close Project
				 * (empty path) survives Linux Qt5 exit. Empty path is stored as an empty string.
				 *
				 * @param [in] prjPath Absolute project directory, or empty when no project is open.
				 */
				static void WriteDefaultLocationToIni(const QString& prjPath);

				/*!
				 * Read Project/DefaultLocation from the app user ini only.
				 * Added: 13.09.2026
				 *
				 * @return Stored path, or empty when closed / key missing (no system fallback).
				 */
				static QString ReadDefaultLocationFromIni();

				const QString& Dir() const override;
				EProjectVersionType eProjectVersionType() const;
				const QString& Vendor() const;
				const QString& PrjName() const;

				/*!
				 * Project create provenance (json or conf fallback).
				 * Added: 11.09.2026
				 */
				const Origin& ProjectOrigin() const;

				/*!
				 * CpuType from Origin (Unknown when unset).
				 * Added: 11.09.2026
				 */
				ECpuType CpuType() const;

				/*!
				 * sourceTemplateId from Origin (empty when unknown).
				 * Added: 11.09.2026
				 */
				QString SourceTemplateId() const;

			private:
				// Changed: 26.11.2026 — Ver1 needs only a unique *_awm; other {soc}_* dirs optional.
				// Changed: 09.09.2026 — Soft-fail invalid Ver1 layout (empty vendor) instead of Q_ASSERT.
				QPair<EProjectVersionType, QString> ProjectCheck(const QString& currentProjectDir);
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
