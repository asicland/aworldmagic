#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Project
		{
			//! New Project field / rule failure codes (Dialog + Designer Shell SSOT). Added: 17.09.2026
			enum class CreateError
			{
				None = 0,
				ParentDirEmpty,
				ParentDirMissing,
				ProjectNameEmpty,
				ProjectNameIllegalChars,
				CpuTypeEmpty,
				ProjectVersionEmpty,
				CpuTypeVersionMismatch,
				SocNameEmptyForVer1,
				SocNameIllegalChars,
				VendorEmpty,
				VendorIllegalChars,
				DesignVersionEmpty,
				DesignVersionIllegalChars,
				ProjectNameOccupied,
				TemplateMissing,
			};

			//! Inputs for Create::Validate (trimmed by caller). Added: 17.09.2026
			struct CreateInput
			{
				QString ParentDir;
				QString ProjectName;
				QString SocName;
				QString Vendor;
				QString DesignVersion;
				ECpuType CpuType = ECpuType::Unknown;
				//! 0=Ver0, 1=Ver1; -1 invalid / unset. Added: 17.09.2026
				int ProjectVersionIndex = -1;
				//! When false, skip destination-exists check (AL_TEST_PROJECT_CREATE). Added: 17.09.2026
				bool CheckOccupied = true;
			};

			/*!
			 * Static New Project validation and CPU/Ver/SOC path rules (no threads / QObject).
			 * Added: 17.09.2026
			 *
			 * Shared by MetroNewProjectDialog inline errors and Designer Shell
			 * `project create -key=value`.
			 */
			class AL_COMM_EXPORT Create
			{
			public:
				Create() = delete;

				/*!
				 * True when empty (caller checks required) or allowlisted and not . / ..
				 * Added: 17.09.2026
				 */
				static bool IsSafeDirectoryNameSegment(QString const& name);

				/*!
				 * QRegularExpression pattern for LineEdit validators (zero-or-more).
				 * Added: 17.09.2026
				 */
				static QString DirectoryNameAllowlistPattern();

				/*!
				 * Default parent folder for new projects (AMagic/project).
				 * Added: 17.09.2026
				 */
				static QString DefaultParentDirectory();

				/*!
				 * Absolute destination path parentDir/projectName.
				 * Added: 17.09.2026
				 */
				static QString BuildDestinationProjectPath(
					QString const& parentDir,
					QString const& projectName);

				// Changed: 02.12.2026 — Always false. No CPU type locks Project Version to Ver0.
				/*!
				 * No CPU type locks Project Version to Ver0.
				 * Added: 17.09.2026
				 */
				static bool RequiresVer0(ECpuType cpuType);

				/*!
				 * No CPU type currently locks Project Version to Ver1.
				 * Added: 17.09.2026
				 * Changed: 22.09.2026 — CA53 removed; always false.
				 */
				static bool RequiresVer1(ECpuType cpuType);

				// Changed: 02.12.2026 — Unset version defaults to Ver0 for Custom only.
				/*!
				 * Force Ver index when Requires*; else return selectedIndex.
				 * Added: 17.09.2026
				 * Changed: 22.09.2026 — Custom with unset version defaults to Ver0 like CM3.
				 */
				static int ResolveProjectVersion(ECpuType cpuType, int selectedIndex);

				/*!
				 * Resolved Ver1 after Requires* / selectedIndex.
				 * Added: 17.09.2026
				 */
				static bool IsProjectVersionVer1(ECpuType cpuType, int selectedIndex);

				/*!
				 * Map 0/1 index to EProjectVersionType (invalid -> Ver_0).
				 * Added: 17.09.2026
				 */
				static EProjectVersionType ToEProjectVersionType(int projectVersionIndex);

				/*!
				 * SOC name required when projectVersionIndex == 1.
				 * Added: 17.09.2026
				 */
				static bool RequiresSocName(int projectVersionIndex);

				/*!
				 * Ver0 -> empty; Ver1 -> trimmed socName.
				 * Added: 17.09.2026
				 */
				static QString NormalizeSocName(int projectVersionIndex, QString const& socName);

				/*!
				 * Template seed folder from AwmProperties (may be empty).
				 * Added: 17.09.2026
				 */
				static QString ResolveTemplatePath(ECpuType cpuType, EProjectVersionType ver);

				/*!
				 * First failing rule; CreateError::None on success.
				 * Added: 17.09.2026
				 */
				static CreateError Validate(CreateInput const& input);

				/*!
				 * English message SSOT (no tr). pathArg fills %1 for Missing/Template.
				 * Added: 17.09.2026
				 */
				static QString Message(CreateError error, QString const& pathArg = QString());
			};

		} // namespace Project
	} // namespace Validation
} // namespace AL_Comm
