#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/Validation/Project/Create.h>
#include <AL_Comm/Validation/Design/Create.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Design
		{

			//-----
			// Function: Create::IsAllowedLibrary()
			// Changed: 22.10.2026 — Also allow subplat0 and subplat1. Stored form stays lowercase.
			// Date: 17.09.2026
			// Project Design New Design allows system, chip, platform, subplat0, or subplat1.
			//-----
			bool Create::IsAllowedLibrary(QString const& library)
			{
				QString const lower = library.trimmed().toLower();
				return lower == QStringLiteral("system")
					|| lower == QStringLiteral("chip")
					|| lower == QStringLiteral("platform")
					|| lower == QStringLiteral("subplat0")
					|| lower == QStringLiteral("subplat1");
			}

			//-----
			// Function: Create::NormalizeLibrary()
			// Date: 17.09.2026
			// Lowercase allowed library; empty when not allowed.
			//-----
			QString Create::NormalizeLibrary(QString const& library)
			{
				QString const lower = library.trimmed().toLower();
				return IsAllowedLibrary(lower) ? lower : QString();
			}

			//-----
			// Function: Create::IsWrapperLibrary()
			// Date: 27.10.2026
			// Design Wrapper allows only subplat0 or subplat1.
			//-----
			bool Create::IsWrapperLibrary(QString const& library)
			{
				QString const lower = library.trimmed().toLower();
				return lower == QStringLiteral("subplat0")
					|| lower == QStringLiteral("subplat1");
			}

			//-----
			// Function: Create::NormalizeWrapperLibrary()
			// Date: 27.10.2026
			// Lowercase subplat0 or subplat1; empty otherwise.
			//-----
			QString Create::NormalizeWrapperLibrary(QString const& library)
			{
				QString const lower = library.trimmed().toLower();
				return IsWrapperLibrary(lower) ? lower : QString();
			}

			//-----
			// Function: Create::WrapperLibraryNotAllowedMessage()
			// Date: 27.10.2026
			// Inline error when Design Wrapper library is outside subplat0/subplat1.
			//-----
			QString Create::WrapperLibraryNotAllowedMessage()
			{
				return QStringLiteral("Library must be one of: subplat0, subplat1.");
			}

			//-----
			// Function: RequiredParentLibrary()
			// Date: 22.10.2026
			// Parent design library that may instantiate this child library.
			// Empty when the child is not chip, platform, subplat0, or subplat1.
			//-----
			static QString RequiredParentLibrary(QString const& childLibrary)
			{
				if (childLibrary == QStringLiteral("chip"))
				{
					return QStringLiteral("system");
				}
				if (childLibrary == QStringLiteral("platform"))
				{
					return QStringLiteral("chip");
				}
				if (childLibrary == QStringLiteral("subplat0"))
				{
					return QStringLiteral("platform");
				}
				if (childLibrary == QStringLiteral("subplat1"))
				{
					return QStringLiteral("subplat0");
				}
				return QString();
			}

			//-----
			// Function: Create::CanInstantiateInParent()
			// Date: 22.10.2026
			// Design-hierarchy libraries may be instantiated only in the parent library.
			// Libraries outside that set stay allowed.
			//-----
			bool Create::CanInstantiateInParent(QString const& childLibrary, QString const& parentLibrary)
			{
				QString const child = NormalizeLibrary(childLibrary);
				if (child.isEmpty())
				{
					return true;
				}

				if (child == QStringLiteral("system"))
				{
					return false;
				}

				QString const requiredParent = RequiredParentLibrary(child);
				if (requiredParent.isEmpty())
				{
					return false;
				}

				return NormalizeLibrary(parentLibrary) == requiredParent;
			}

			//-----
			// Function: Create::InstantiateDeniedMessage()
			// Date: 22.10.2026
			// English refusal for a design-hierarchy drop whose parent library does not match.
			//-----
			QString Create::InstantiateDeniedMessage(QString const& childLibrary, QString const& parentLibrary)
			{
				if (CanInstantiateInParent(childLibrary, parentLibrary))
				{
					return QString();
				}

				QString const child = NormalizeLibrary(childLibrary);
				QString const parent = parentLibrary.trimmed().toLower();
				if (child == QStringLiteral("system"))
				{
					return QStringLiteral("A system component cannot be instantiated in another design.");
				}

				QString const requiredParent = RequiredParentLibrary(child);
				if (requiredParent.isEmpty())
				{
					return QString();
				}

				return QStringLiteral("A %1 component can only be instantiated in a %2 design. This design library is '%3'.")
					.arg(child, requiredParent, parent);
			}

			//-----
			// Function: Create::BuildDestinationDesignPath()
			// Date: 17.09.2026
			// Absolute designs_vlnv folder for Component VLNV occupied checks.
			//-----
			QString Create::BuildDestinationDesignPath(
				QString const& vendor,
				QString const& library,
				QString const& name,
				QString const& version)
			{
				auto awm = AwmProperties::Inst()->Project_Default_awm();
				if (!awm)
				{
					return QString();
				}
				VLNV vlnv;
				vlnv.setType(VLNV::COMPONENT);
				vlnv.setVendor(vendor.trimmed());
				vlnv.setLibrary(NormalizeLibrary(library));
				vlnv.setName(name.trimmed());
				vlnv.setVersion(version.trimmed());
				return awm->designs_vlnv(vlnv);
			}

			//-----
			// Function: Create::BuildComponentVlnv()
			// Date: 17.09.2026
			// COMPONENT VLNV after successful Validate (caller must Validate first).
			//-----
			VLNV Create::BuildComponentVlnv(CreateInput const& input)
			{
				VLNV vlnv;
				vlnv.setType(VLNV::COMPONENT);
				vlnv.setVendor(input.Vendor.trimmed());
				vlnv.setLibrary(NormalizeLibrary(input.Library));
				vlnv.setName(input.Name.trimmed());
				vlnv.setVersion(input.Version.trimmed());
				return vlnv;
			}

			//-----
			// Function: Create::Validate()
			// Date: 17.09.2026
			// Field rules + optional project-open and designs_vlnv occupied checks.
			//-----
			CreateError Create::Validate(CreateInput const& input)
			{
				if (input.CheckProjectOpen)
				{
					auto prj = AwmProperties::Inst()->Project_Default();
					if (!prj || prj->Dir().trimmed().isEmpty())
					{
						return CreateError::ProjectNotOpen;
					}
				}

				QString const vendor = input.Vendor.trimmed();
				if (vendor.isEmpty())
				{
					return CreateError::VendorEmpty;
				}
				if (!Project::Create::IsSafeDirectoryNameSegment(vendor))
				{
					return CreateError::VendorIllegalChars;
				}

				QString const library = input.Library.trimmed();
				if (library.isEmpty())
				{
					return CreateError::LibraryEmpty;
				}
				if (!IsAllowedLibrary(library))
				{
					return CreateError::LibraryNotAllowed;
				}

				QString const name = input.Name.trimmed();
				if (name.isEmpty())
				{
					return CreateError::NameEmpty;
				}
				if (!Project::Create::IsSafeDirectoryNameSegment(name))
				{
					return CreateError::NameIllegalChars;
				}

				QString const version = input.Version.trimmed();
				if (version.isEmpty())
				{
					return CreateError::VersionEmpty;
				}
				if (!Project::Create::IsSafeDirectoryNameSegment(version))
				{
					return CreateError::VersionIllegalChars;
				}

				if (input.CheckOccupied)
				{
					QString const destPath = BuildDestinationDesignPath(
						vendor, library, name, version);
					if (!destPath.isEmpty() && QDir(destPath).exists())
					{
						return CreateError::ComponentOccupied;
					}
				}

				return CreateError::None;
			}

			//-----
			// Function: Create::Message()
			// Changed: 22.10.2026 — LibraryNotAllowed lists subplat0 and subplat1.
			// Date: 17.09.2026
			// English SSOT matching Metro New Design inline errors.
			//-----
			QString Create::Message(CreateError error)
			{
				switch (error)
				{
				case CreateError::None:
					return QString();
				case CreateError::ProjectNotOpen:
					return QStringLiteral("No project is open.");
				case CreateError::VendorEmpty:
					return QStringLiteral("Vendor field must be filled");
				case CreateError::VendorIllegalChars:
					return QStringLiteral(
						"Vendor contains characters that are not allowed in a folder name");
				case CreateError::LibraryEmpty:
					return QStringLiteral("Library field must be filled");
				// Changed: 22.10.2026 — Include optional subplat0 and subplat1 libraries.
				case CreateError::LibraryNotAllowed:
					return QStringLiteral(
						"Library must be one of: system, chip, platform, subplat0, subplat1.");
				case CreateError::NameEmpty:
					return QStringLiteral("Name field must be filled");
				case CreateError::NameIllegalChars:
					return QStringLiteral(
						"Name contains characters that are not allowed in a folder name");
				case CreateError::VersionEmpty:
					return QStringLiteral("Version field must be filled");
				case CreateError::VersionIllegalChars:
					return QStringLiteral(
						"Version contains characters that are not allowed in a folder name");
				case CreateError::ComponentOccupied:
					return QStringLiteral("Project Design already contains this VLNV.");
				}
				return QString();
			}

		} // namespace Design
	} // namespace Validation
} // namespace AL_Comm
