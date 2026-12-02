#include <AL_Comm/BuildOptions.h>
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

				RenameError EmptyFieldError(QString const& vendor, QString const& library, QString const& name, QString const& version)
				{
					if (vendor.isEmpty())
					{
						return RenameError::VendorEmpty;
					}
					if (library.isEmpty())
					{
						return RenameError::LibraryEmpty;
					}
					if (name.isEmpty())
					{
						return RenameError::NameEmpty;
					}
					if (version.isEmpty())
					{
						return RenameError::VersionEmpty;
					}
					return RenameError::None;
				}
			}

			//-----
			// Function: Rename::ParseDisplayVlnv()
			// Date: 05.11.2026
			// Split a colon display VLNV into four non-empty fields.
			//-----
			RenameError Rename::ParseDisplayVlnv(
				QString const& text,
				QString& vendor,
				QString& library,
				QString& name,
				QString& version)
			{
				QStringList const parts = text.trimmed().split(QLatin1Char(':'));
				if (parts.size() != 4)
				{
					return RenameError::VlnvFormat;
				}

				vendor = parts.at(0).trimmed();
				library = parts.at(1).trimmed();
				name = parts.at(2).trimmed();
				version = parts.at(3).trimmed();
				return EmptyFieldError(vendor, library, name, version);
			}

			//-----
			// Function: Rename::BuildDest()
			// Date: 05.11.2026
			// Dest keeps the source IP-XACT type.
			//-----
			VLNV Rename::BuildDest(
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
			// Function: Rename::ValidateTyped()
			// Date: 05.11.2026
			// Dialog and Behavior share this order: empty, unchanged, type, handler, source, dest.
			//-----
			RenameError Rename::ValidateTyped(
				VLNV const& current,
				QString const& vendor,
				QString const& library,
				QString const& name,
				QString const& version,
				RenameLibraryFacts const& facts)
			{
				QString const vendorText = vendor.trimmed();
				QString const libraryText = library.trimmed();
				QString const nameText = name.trimmed();
				QString const versionText = version.trimmed();
				RenameError const emptyError = EmptyFieldError(vendorText, libraryText, nameText, versionText);
				if (emptyError != RenameError::None)
				{
					return emptyError;
				}

				VLNV const dest = BuildDest(current, vendorText, libraryText, nameText, versionText);
				if (dest == current)
				{
					return RenameError::Unchanged;
				}
				if (!IsSupportedType(current.getType()))
				{
					return RenameError::UnsupportedType;
				}
				if (!facts.HasHandler)
				{
					return RenameError::HandlerMissing;
				}
				if (!facts.ContainsSource)
				{
					return RenameError::SourceMissing;
				}
				if (facts.ContainsDest)
				{
					return RenameError::DestExists;
				}
				return RenameError::None;
			}

			//-----
			// Function: Rename::PrepareFromDisplay()
			// Date: 05.11.2026
			// Shell path: options, colon format, then one Project Library type match.
			//-----
			PreparedRename Rename::PrepareFromDisplay(
				bool hasCurrent,
				QString const& currentText,
				bool hasNew,
				QString const& newText,
				QList<VLNV> const& libraryVlnvs,
				bool hasHandler)
			{
				PreparedRename prepared;
				if (!hasCurrent)
				{
					prepared.Error = RenameError::MissingCurrentOption;
					return prepared;
				}
				if (!hasNew)
				{
					prepared.Error = RenameError::MissingNewOption;
					return prepared;
				}

				QString vendor;
				QString library;
				QString name;
				QString version;
				RenameError const currentFormat = ParseDisplayVlnv(currentText, vendor, library, name, version);
				if (currentFormat != RenameError::None)
				{
					prepared.Error = currentFormat;
					return prepared;
				}

				QString newVendor;
				QString newLibrary;
				QString newName;
				QString newVersion;
				RenameError const newFormat = ParseDisplayVlnv(newText, newVendor, newLibrary, newName, newVersion);
				if (newFormat != RenameError::None)
				{
					prepared.Error = newFormat;
					return prepared;
				}

				if (!hasHandler)
				{
					prepared.Error = RenameError::HandlerMissing;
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
					prepared.Error = RenameError::SourceMissing;
					return prepared;
				}

				VLNV::IPXactType matchedType = matches.first().getType();
				for (VLNV const& match : matches)
				{
					if (match.getType() != matchedType)
					{
						prepared.Error = RenameError::Ambiguous;
						return prepared;
					}
				}

				prepared.Current = VLNV(matchedType, vendor, library, name, version);
				prepared.Dest = BuildDest(prepared.Current, newVendor, newLibrary, newName, newVersion);
				RenameLibraryFacts facts;
				facts.HasHandler = true;
				facts.ContainsSource = true;
				for (VLNV const& vlnv : libraryVlnvs)
				{
					if (vlnv == prepared.Dest)
					{
						facts.ContainsDest = true;
						break;
					}
				}
				prepared.Error = ValidateTyped(
					prepared.Current, newVendor, newLibrary, newName, newVersion, facts);
				return prepared;
			}

			//-----
			// Function: Rename::Message()
			// Date: 05.11.2026
			// Single English sentence for dialog, shell, and Behavior logs.
			//-----
			QString Rename::Message(RenameError error)
			{
				switch (error)
				{
				case RenameError::None:
					return QString();
				case RenameError::VendorEmpty:
					return QStringLiteral("Vendor field must be filled");
				case RenameError::LibraryEmpty:
					return QStringLiteral("Library field must be filled");
				case RenameError::NameEmpty:
					return QStringLiteral("Name field must be filled");
				case RenameError::VersionEmpty:
					return QStringLiteral("Version field must be filled");
				case RenameError::Unchanged:
					return QStringLiteral("VLNV is unchanged. Edit at least one field.");
				case RenameError::DestExists:
					return QStringLiteral("The Project Library already contains this VLNV.");
				case RenameError::HandlerMissing:
					return QStringLiteral("Project Library handler is not available.");
				case RenameError::SourceMissing:
					return QStringLiteral("The Project Library does not contain this VLNV.");
				case RenameError::UnsupportedType:
					return QStringLiteral("This VLNV type cannot be renamed.");
				case RenameError::Ambiguous:
					return QStringLiteral("More than one Project Library document matches this VLNV.");
				case RenameError::VlnvFormat:
					return QStringLiteral("VLNV must be vendor:library:name:version.");
				case RenameError::MissingCurrentOption:
					return QStringLiteral("Option -cur-vlnv is required.");
				case RenameError::MissingNewOption:
					return QStringLiteral("Option -new-vlnv is required.");
				}
				return QStringLiteral("Rename VLNV failed.");
			}
		}
	}
}
