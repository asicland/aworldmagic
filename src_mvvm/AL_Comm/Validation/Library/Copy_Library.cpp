#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/Validation/Library/Copy.h>
#include <AL_Comm/Validation/Library/Rename.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Library
		{
			namespace
			{
				bool IsSupportedType(VLNV::IPXactType type)
				{
					return type == VLNV::COMPONENT
						|| type == VLNV::BUSDEFINITION
						|| type == VLNV::ABSTRACTIONDEFINITION;
				}

				bool SameFieldsIgnoreCase(VLNV const& left, VLNV const& right)
				{
					return left.getVendor().compare(right.getVendor(), Qt::CaseInsensitive) == 0
						&& left.getLibrary().compare(right.getLibrary(), Qt::CaseInsensitive) == 0
						&& left.getName().compare(right.getName(), Qt::CaseInsensitive) == 0
						&& left.getVersion().compare(right.getVersion(), Qt::CaseInsensitive) == 0;
				}

				CopyError MapParseError(RenameError error)
				{
					switch (error)
					{
					case RenameError::None:
						return CopyError::None;
					case RenameError::VendorEmpty:
						return CopyError::VendorEmpty;
					case RenameError::LibraryEmpty:
						return CopyError::LibraryEmpty;
					case RenameError::NameEmpty:
						return CopyError::NameEmpty;
					case RenameError::VersionEmpty:
						return CopyError::VersionEmpty;
					case RenameError::VlnvFormat:
						return CopyError::VlnvFormat;
					default:
						return CopyError::VlnvFormat;
					}
				}

				CopyError EmptyFieldError(QString const& vendor, QString const& library, QString const& name, QString const& version)
				{
					if (vendor.isEmpty())
					{
						return CopyError::VendorEmpty;
					}
					if (library.isEmpty())
					{
						return CopyError::LibraryEmpty;
					}
					if (name.isEmpty())
					{
						return CopyError::NameEmpty;
					}
					if (version.isEmpty())
					{
						return CopyError::VersionEmpty;
					}
					return CopyError::None;
				}
			}

			//-----
			// Function: Copy::BuildDest()
			// Date: 05.11.2026
			// Dest keeps the source IP-XACT type.
			//-----
			VLNV Copy::BuildDest(
				VLNV const& current,
				QString const& vendor,
				QString const& library,
				QString const& name,
				QString const& version)
			{
				return VLNV(
					current.getType(),
					vendor.trimmed(),
					library.trimmed(),
					name.trimmed(),
					version.trimmed());
			}

			//-----
			// Function: Copy::BusAbsDest()
			// Date: 05.11.2026
			// AbsDef name stays. Vendor, library, and version follow the new Bus.
			//-----
			VLNV Copy::BusAbsDest(VLNV const& srcAbs, VLNV const& destBus)
			{
				return VLNV(
					VLNV::ABSTRACTIONDEFINITION,
					destBus.getVendor(),
					destBus.getLibrary(),
					srcAbs.getName(),
					destBus.getVersion());
			}

			//-----
			// Function: Copy::FactsFromLibrary()
			// Date: 05.11.2026
			// Source is type-sensitive. Dest collision ignores case and type.
			//-----
			CopyLibraryFacts Copy::FactsFromLibrary(
				VLNV const& current,
				VLNV const& dest,
				QList<VLNV> const& libraryVlnvs,
				bool hasHandler)
			{
				CopyLibraryFacts facts;
				facts.HasHandler = hasHandler;
				if (!hasHandler)
				{
					return facts;
				}
				for (VLNV const& vlnv : libraryVlnvs)
				{
					if (vlnv.getType() == current.getType() && vlnv == current)
					{
						facts.ContainsSource = true;
					}
					if (SameFieldsIgnoreCase(vlnv, dest))
					{
						facts.ContainsDest = true;
					}
				}
				return facts;
			}

			//-----
			// Function: Copy::ValidateTyped()
			// Date: 05.11.2026
			// Dialog and Behavior share this order: empty, unchanged, type, handler, source, dest.
			//-----
			CopyError Copy::ValidateTyped(
				VLNV const& current,
				QString const& vendor,
				QString const& library,
				QString const& name,
				QString const& version,
				CopyLibraryFacts const& facts)
			{
				QString const vendorText = vendor.trimmed();
				QString const libraryText = library.trimmed();
				QString const nameText = name.trimmed();
				QString const versionText = version.trimmed();
				CopyError const emptyError = EmptyFieldError(vendorText, libraryText, nameText, versionText);
				if (emptyError != CopyError::None)
				{
					return emptyError;
				}

				VLNV const dest = BuildDest(current, vendorText, libraryText, nameText, versionText);
				if (dest.getType() == current.getType() && dest == current)
				{
					return CopyError::Unchanged;
				}
				if (!IsSupportedType(current.getType()))
				{
					return CopyError::UnsupportedType;
				}
				if (!facts.HasHandler)
				{
					return CopyError::HandlerMissing;
				}
				if (!facts.ContainsSource)
				{
					return CopyError::SourceMissing;
				}
				if (facts.ContainsDest)
				{
					return CopyError::DestExists;
				}
				return CopyError::None;
			}

			//-----
			// Function: Copy::ValidateBusAbs()
			// Date: 05.11.2026
			// A Bus copy needs every child AbsDef, and none of those dest VLNVs may exist.
			//-----
			CopyBusAbsCheck Copy::ValidateBusAbs(
				VLNV const& destBus,
				QList<VLNV> const& sourceAbs,
				QList<VLNV> const& libraryVlnvs)
			{
				CopyBusAbsCheck check;
				QList<VLNV> abstractions;
				for (VLNV const& vlnv : sourceAbs)
				{
					if (vlnv.getType() == VLNV::ABSTRACTIONDEFINITION)
					{
						abstractions.append(vlnv);
					}
				}
				if (abstractions.isEmpty())
				{
					check.Error = CopyError::NoAbsDef;
					return check;
				}

				for (VLNV const& srcAbs : abstractions)
				{
					VLNV const destAbs = BusAbsDest(srcAbs, destBus);
					for (VLNV const& existing : libraryVlnvs)
					{
						if (SameFieldsIgnoreCase(existing, destAbs))
						{
							check.Error = CopyError::AbsDestExists;
							check.Detail = destAbs.toDisplayString();
							return check;
						}
					}
				}
				return check;
			}

			//-----
			// Function: Copy::PrepareFromDisplay()
			// Date: 05.11.2026
			// Shell path: options, Rename colon split, then one Project Library type match.
			//-----
			PreparedCopy Copy::PrepareFromDisplay(
				bool hasCurrent,
				QString const& currentText,
				bool hasNew,
				QString const& newText,
				QList<VLNV> const& libraryVlnvs,
				bool hasHandler)
			{
				PreparedCopy prepared;
				if (!hasCurrent)
				{
					prepared.Error = CopyError::MissingCurrentOption;
					return prepared;
				}
				if (!hasNew)
				{
					prepared.Error = CopyError::MissingNewOption;
					return prepared;
				}

				QString vendor;
				QString library;
				QString name;
				QString version;
				CopyError const currentFormat = MapParseError(
					Rename::ParseDisplayVlnv(currentText, vendor, library, name, version));
				if (currentFormat != CopyError::None)
				{
					prepared.Error = currentFormat;
					return prepared;
				}

				QString newVendor;
				QString newLibrary;
				QString newName;
				QString newVersion;
				CopyError const newFormat = MapParseError(
					Rename::ParseDisplayVlnv(newText, newVendor, newLibrary, newName, newVersion));
				if (newFormat != CopyError::None)
				{
					prepared.Error = newFormat;
					return prepared;
				}

				if (!hasHandler)
				{
					prepared.Error = CopyError::HandlerMissing;
					return prepared;
				}

				QList<VLNV> matches;
				for (VLNV const& vlnv : libraryVlnvs)
				{
					if (vlnv.getVendor() == vendor
						&& vlnv.getLibrary() == library
						&& vlnv.getName() == name
						&& vlnv.getVersion() == version)
					{
						matches.append(vlnv);
					}
				}
				if (matches.isEmpty())
				{
					prepared.Error = CopyError::SourceMissing;
					return prepared;
				}

				VLNV::IPXactType matchedType = matches.first().getType();
				for (VLNV const& match : matches)
				{
					if (match.getType() != matchedType)
					{
						prepared.Error = CopyError::Ambiguous;
						return prepared;
					}
				}

				prepared.Current = VLNV(matchedType, vendor, library, name, version);
				prepared.Dest = BuildDest(prepared.Current, newVendor, newLibrary, newName, newVersion);
				CopyLibraryFacts const facts = FactsFromLibrary(
					prepared.Current, prepared.Dest, libraryVlnvs, true);
				prepared.Error = ValidateTyped(
					prepared.Current, newVendor, newLibrary, newName, newVersion, facts);
				return prepared;
			}

			//-----
			// Function: Copy::Message()
			// Date: 05.11.2026
			// Single English sentence for dialog, shell, and Behavior logs.
			//-----
			QString Copy::Message(CopyError error, QString const& detail)
			{
				switch (error)
				{
				case CopyError::None:
					return QString();
				case CopyError::VendorEmpty:
					return QStringLiteral("Vendor field must be filled");
				case CopyError::LibraryEmpty:
					return QStringLiteral("Library field must be filled");
				case CopyError::NameEmpty:
					return QStringLiteral("Name field must be filled");
				case CopyError::VersionEmpty:
					return QStringLiteral("Version field must be filled");
				case CopyError::Unchanged:
					return QStringLiteral("The new VLNV is the same as the original.");
				case CopyError::DestExists:
					return QStringLiteral("The Project Library already contains this VLNV.");
				case CopyError::HandlerMissing:
					return QStringLiteral("Library handler is not available.");
				case CopyError::SourceMissing:
					return QStringLiteral("This document is no longer in the Project Library.");
				case CopyError::UnsupportedType:
					return QStringLiteral("This document type cannot be copied in the Project Library.");
				case CopyError::Ambiguous:
					return QStringLiteral("More than one Project Library document matches this VLNV.");
				case CopyError::VlnvFormat:
					return QStringLiteral("VLNV must be vendor:library:name:version.");
				case CopyError::MissingCurrentOption:
					return QStringLiteral("Missing -cur-vlnv.");
				case CopyError::MissingNewOption:
					return QStringLiteral("Missing -new-vlnv.");
				case CopyError::NoAbsDef:
					return QStringLiteral("This bus definition has no abstraction definition to copy.");
				case CopyError::AbsDestExists:
					return QStringLiteral("The Project Library already contains this abstraction definition: ") + detail;
				}
				return QStringLiteral("Copy VLNV failed.");
			}
		}
	}
}
