#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Project/Create.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Project
		{

			//-----
			// Function: Create::IsSafeDirectoryNameSegment()
			// Date: 17.09.2026
			// True when empty (caller checks required) or matches allowlist and is not . / ..
			//-----
			bool Create::IsSafeDirectoryNameSegment(QString const& name)
			{
				if (name.isEmpty())
				{
					return true;
				}
				if (name == QLatin1String(".") || name == QLatin1String(".."))
				{
					return false;
				}
				static QRegularExpression const re(QStringLiteral("^[A-Za-z0-9._-]+$"));
				return re.match(name).hasMatch();
			}

			//-----
			// Function: Create::DirectoryNameAllowlistPattern()
			// Date: 17.09.2026
			// Zero-or-more allowlist for QRegularExpressionValidator while typing.
			//-----
			QString Create::DirectoryNameAllowlistPattern()
			{
				return QStringLiteral("^[A-Za-z0-9._-]*$");
			}

			//-----
			// Function: Create::DefaultParentDirectory()
			// Date: 17.09.2026
			// AMagic/project default parent for New Project.
			//-----
			QString Create::DefaultParentDirectory()
			{
				return AwmProperties::Inst()->getDir_AMagic_project();
			}

			//-----
			// Function: Create::BuildDestinationProjectPath()
			// Date: 17.09.2026
			// Absolute cleaned path parentDir/projectName for occupied checks.
			//-----
			QString Create::BuildDestinationProjectPath(
				QString const& parentDir,
				QString const& projectName)
			{
				QString projectPath = QDir::cleanPath(QDir(parentDir).absoluteFilePath(projectName));
				if (!QFileInfo(projectPath).isAbsolute())
				{
					projectPath = QFileInfo(projectPath).absoluteFilePath();
				}
				return projectPath;
			}

			//-----
			// Function: Create::RequiresVer0()
			// Date: 17.09.2026
			// Changed: 02.12.2026 — Always false. CM0 and RISC-V were the only Ver0 locks.
			//-----
			bool Create::RequiresVer0(ECpuType cpuType)
			{
				Q_UNUSED(cpuType);
				return false;
			}

			//-----
			// Function: Create::RequiresVer1()
			// Date: 17.09.2026
			// No CPU type locks Project Version to Ver1.
			// Changed: 22.09.2026 — CA53 removed; always false.
			//-----
			bool Create::RequiresVer1(ECpuType cpuType)
			{
				Q_UNUSED(cpuType);
				return false;
			}

			//-----
			// Function: Create::ResolveProjectVersion()
			// Date: 17.09.2026
			// Force 0/1 when Requires*; else return selectedIndex.
			// Changed: 22.09.2026 — Custom with unset version defaults to Ver0 (like CM3).
			// Changed: 02.12.2026 — Unset version defaults to Ver0 for Custom only.
			//-----
			int Create::ResolveProjectVersion(ECpuType cpuType, int selectedIndex)
			{
				if (RequiresVer0(cpuType))
				{
					return 0;
				}
				if (RequiresVer1(cpuType))
				{
					return 1;
				}
				// Changed: 17.09.2026 — CM3 with unset version defaults to Ver0 (Shell parity).
				// Changed: 22.09.2026 — Custom same default when Shell omits -project_version.
				// Changed: 02.12.2026 — Custom is the only type that defaults an unset version to Ver0.
				if (cpuType == ECpuType::Custom && selectedIndex < 0)
				{
					return 0;
				}
				return selectedIndex;
			}

			//-----
			// Function: Create::IsProjectVersionVer1()
			// Date: 17.09.2026
			// True when resolved project version index is 1.
			//-----
			bool Create::IsProjectVersionVer1(ECpuType cpuType, int selectedIndex)
			{
				return ResolveProjectVersion(cpuType, selectedIndex) == 1;
			}

			//-----
			// Function: Create::ToEProjectVersionType()
			// Date: 17.09.2026
			// Map 1 -> Ver_1, otherwise Ver_0.
			//-----
			EProjectVersionType Create::ToEProjectVersionType(int projectVersionIndex)
			{
				return projectVersionIndex == 1
					? EProjectVersionType::Ver_1
					: EProjectVersionType::Ver_0;
			}

			//-----
			// Function: Create::RequiresSocName()
			// Date: 17.09.2026
			// SOC is required only for Ver1 layout.
			//-----
			bool Create::RequiresSocName(int projectVersionIndex)
			{
				return projectVersionIndex == 1;
			}

			//-----
			// Function: Create::NormalizeSocName()
			// Date: 17.09.2026
			// Ver0 clears SOC; Ver1 keeps trimmed value.
			//-----
			QString Create::NormalizeSocName(int projectVersionIndex, QString const& socName)
			{
				if (!RequiresSocName(projectVersionIndex))
				{
					return QString();
				}
				return socName.trimmed();
			}

			//-----
			// Function: Create::ResolveTemplatePath()
			// Date: 17.09.2026
			// Seed template folder from AwmProperties (empty if missing/unsupported).
			//-----
			QString Create::ResolveTemplatePath(ECpuType cpuType, EProjectVersionType ver)
			{
				return AwmProperties::Inst()->getDir_AMagic_core_project(cpuType, ver);
			}

			//-----
			// Function: Create::Validate()
			// Date: 17.09.2026
			// First failing New Project rule; same order as Metro OnAffirmative.
			//-----
			CreateError Create::Validate(CreateInput const& input)
			{
				if (input.ParentDir.trimmed().isEmpty())
				{
					return CreateError::ParentDirEmpty;
				}
				if (!QDir(input.ParentDir.trimmed()).exists())
				{
					return CreateError::ParentDirMissing;
				}

				QString const projectName = input.ProjectName.trimmed();
				if (projectName.isEmpty())
				{
					return CreateError::ProjectNameEmpty;
				}
				if (!IsSafeDirectoryNameSegment(projectName))
				{
					return CreateError::ProjectNameIllegalChars;
				}

				if (input.CpuType == ECpuType::Unknown)
				{
					return CreateError::CpuTypeEmpty;
				}

				int const resolvedVer = ResolveProjectVersion(input.CpuType, input.ProjectVersionIndex);
				if (resolvedVer < 0)
				{
					return CreateError::ProjectVersionEmpty;
				}
				if (RequiresVer0(input.CpuType) && input.ProjectVersionIndex == 1)
				{
					return CreateError::CpuTypeVersionMismatch;
				}
				if (RequiresVer1(input.CpuType) && input.ProjectVersionIndex == 0)
				{
					return CreateError::CpuTypeVersionMismatch;
				}

				QString const socName = NormalizeSocName(resolvedVer, input.SocName);
				if (RequiresSocName(resolvedVer) && socName.isEmpty())
				{
					return CreateError::SocNameEmptyForVer1;
				}
				if (!socName.isEmpty() && !IsSafeDirectoryNameSegment(socName))
				{
					return CreateError::SocNameIllegalChars;
				}

				QString const vendor = input.Vendor.trimmed();
				if (vendor.isEmpty())
				{
					return CreateError::VendorEmpty;
				}
				if (!IsSafeDirectoryNameSegment(vendor))
				{
					return CreateError::VendorIllegalChars;
				}

				QString const designVersion = input.DesignVersion.trimmed();
				if (designVersion.isEmpty())
				{
					return CreateError::DesignVersionEmpty;
				}
				if (!IsSafeDirectoryNameSegment(designVersion))
				{
					return CreateError::DesignVersionIllegalChars;
				}

				QString const projectPath = BuildDestinationProjectPath(
					input.ParentDir.trimmed(),
					projectName);
				if (input.CheckOccupied && QDir(projectPath).exists())
				{
					return CreateError::ProjectNameOccupied;
				}

				EProjectVersionType const eVer = ToEProjectVersionType(resolvedVer);
				QString const srcTemplatePath = ResolveTemplatePath(input.CpuType, eVer);
				if (srcTemplatePath.isEmpty() || !QDir(srcTemplatePath).exists())
				{
					return CreateError::TemplateMissing;
				}

				return CreateError::None;
			}

			//-----
			// Function: Create::Message()
			// Date: 17.09.2026
			// English SSOT matching Metro New Project inline errors.
			//-----
			QString Create::Message(CreateError error, QString const& pathArg)
			{
				switch (error)
				{
				case CreateError::None:
					return QString();
				case CreateError::ParentDirEmpty:
					return QStringLiteral("Project directory field must be filled");
				case CreateError::ParentDirMissing:
					return QStringLiteral("Project directory does not exist: %1").arg(pathArg);
				case CreateError::ProjectNameEmpty:
					return QStringLiteral("Project name field must be filled");
				case CreateError::ProjectNameIllegalChars:
					return QStringLiteral(
						"Project name contains characters that are not allowed in a folder name");
				case CreateError::CpuTypeEmpty:
					return QStringLiteral("CPU type field must be filled");
				case CreateError::ProjectVersionEmpty:
					return QStringLiteral("Project version field must be filled");
				case CreateError::CpuTypeVersionMismatch:
					return QStringLiteral(
						"CPU type and Project Version combination is not allowed");
				case CreateError::SocNameEmptyForVer1:
					return QStringLiteral("SOC name field must be filled for Project Version Ver1");
				case CreateError::SocNameIllegalChars:
					return QStringLiteral(
						"SOC name contains characters that are not allowed in a folder name");
				case CreateError::VendorEmpty:
					return QStringLiteral("Design vendor field must be filled");
				case CreateError::VendorIllegalChars:
					return QStringLiteral(
						"Vendor contains characters that are not allowed in a folder name");
				case CreateError::DesignVersionEmpty:
					return QStringLiteral("Design version field must be filled");
				case CreateError::DesignVersionIllegalChars:
					return QStringLiteral(
						"Design version contains characters that are not allowed in a folder name");
				case CreateError::ProjectNameOccupied:
					return QStringLiteral("Project name aleady occupied");
				case CreateError::TemplateMissing:
					return QStringLiteral("Cannot find source template: %1").arg(pathArg);
				}
				return QString();
			}

		} // namespace Project
	} // namespace Validation
} // namespace AL_Comm
