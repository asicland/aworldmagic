#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			/*!
			 * Template/create provenance for a project root (awm.project.json).
			 * Added: 11.09.2026
			 *
			 * Written at New Project create; read when Default Props rebuild so AWM
			 * knows sourceTemplateId / cpuType after Open or Manual Reload.
			 */
			class AL_COMM_EXPORT Origin
			{
			private:
				int _SchemaVersion = 0;
				QString _CreationKind;
				QString _CreatedAt;
				QString _CreatedByAwmVersion;
				QString _SourceTemplateId;
				ECpuType _CpuType = ECpuType::Unknown;
				EProjectVersionType _ProjectVersionType = EProjectVersionType::Ver_0;
				QString _Vendor;
				QString _ProjectName;
				QString _IpxactVersion;
				QString _SocName;
				//! True when fields came from awm.project.json (not awm.conf fallback). Added: 11.09.2026
				bool _LoadedFromJson = false;

			public:
				Origin() = default;

				/*!
				 * Absolute path of awm.project.json under the project root.
				 * Added: 11.09.2026
				 */
				static QString MetaFilePath(const QString& projectRoot);

				/*!
				 * True when awm.project.json exists under projectRoot.
				 * Added: 11.09.2026
				 */
				static bool Exists(const QString& projectRoot);

				/*!
				 * Build provenance for a New-From-Seed create (fills timestamps and template id).
				 * Added: 11.09.2026
				 */
				static Origin MakeForNewFromSeed(
					const QString& projectName,
					const QString& vendor,
					const QString& ipxactVersion,
					EProjectVersionType projectVersionType,
					ECpuType cpuType,
					const QString& socName);

				/*!
				 * Write awm.project.json to projectRoot. Returns false on I/O failure.
				 * Added: 11.09.2026
				 */
				static bool Write(const QString& projectRoot, Origin const& origin);

				/*!
				 * Write only when awm.project.json is missing (covers Python Create path).
				 * Added: 11.09.2026
				 */
				static bool WriteIfMissing(const QString& projectRoot, Origin const& origin);

				/*!
				 * Read awm.project.json; empty Unknown origin if missing or invalid.
				 * Added: 11.09.2026
				 */
				static Origin Read(const QString& projectRoot);

				/*!
				 * Prefer json; else fill cpuType from awm.conf Project/cpuType when present.
				 * Added: 11.09.2026
				 */
				static Origin ReadWithFallback(const QString& projectRoot);

				/*!
				 * True when provenance was loaded from awm.project.json.
				 * Added: 11.09.2026
				 */
				bool IsKnown() const;

				int SchemaVersion() const;
				const QString& CreationKind() const;
				const QString& CreatedAt() const;
				const QString& CreatedByAwmVersion() const;
				const QString& SourceTemplateId() const;
				ECpuType CpuType() const;
				EProjectVersionType ProjectVersionType() const;
				const QString& Vendor() const;
				const QString& ProjectName() const;
				const QString& IpxactVersion() const;
				const QString& SocName() const;
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
