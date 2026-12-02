#pragma once

#include <AL_Comm/BuildOptionsH.h>
#include <AL_Comm/VLNV.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Library
		{
			//! Project Library VLNV rename failure codes (dialog, shell, Behavior). Added: 05.11.2026
			enum class RenameError
			{
				None = 0,
				VendorEmpty,
				LibraryEmpty,
				NameEmpty,
				VersionEmpty,
				Unchanged,
				DestExists,
				HandlerMissing,
				SourceMissing,
				UnsupportedType,
				Ambiguous,
				VlnvFormat,
				MissingCurrentOption,
				MissingNewOption,
			};

			/*!
			 * Shell parse result: typed current and dest VLNVs, or an error.
			 * Added: 05.11.2026
			 *
			 * Display strings have no IP-XACT type. The type is taken from the
			 * single Project Library document that matches vendor:library:name:version.
			 */
			struct PreparedRename
			{
				RenameError Error = RenameError::None;
				VLNV Current;
				VLNV Dest;
			};

			/*!
			 * Project Library facts supplied by the caller.
			 * Added: 05.11.2026
			 *
			 * AL_Comm does not link the library handler. Dialog, shell, and Behavior
			 * fill this from ProjectLibraryHandler before ValidateTyped().
			 */
			struct RenameLibraryFacts
			{
				bool HasHandler = false;
				bool ContainsSource = false;
				bool ContainsDest = false;
			};

			/*!
			 * Shared Project Library rename checks. No widgets and no file writes.
			 * Added: 05.11.2026
			 *
			 * MetroRenameVLNVDialog, Designer Shell prjlib rename, and
			 * ProjectLibraryRename all use Message() for the English text.
			 */
			class AL_COMM_EXPORT Rename
			{
			public:
				Rename() = delete;

				/*!
				 * Split vendor:library:name:version into four trimmed fields.
				 * Added: 05.11.2026
				 *
				 * A field that is empty after trim returns that field's empty error.
				 * Any other shape returns VlnvFormat.
				 *
				 * @param [in] text Display VLNV, quotes already removed.
				 * @param [out] vendor Vendor field.
				 * @param [out] library Library field.
				 * @param [out] name Name field.
				 * @param [out] version Version field.
				 * @return RenameError::None when all four fields are non-empty.
				 */
				static RenameError ParseDisplayVlnv(
					QString const& text,
					QString& vendor,
					QString& library,
					QString& name,
					QString& version);

				/*!
				 * Check a typed current VLNV and the four new fields.
				 * Added: 05.11.2026
				 *
				 * Empty fields, then unchanged, then unsupported type, then the
				 * Project Library handler, source presence, and dest collision.
				 * Dest is built with current's IP-XACT type.
				 *
				 * @param [in] current Leaf or resolved source VLNV.
				 * @param [in] vendor New vendor.
				 * @param [in] library New library.
				 * @param [in] name New name.
				 * @param [in] version New version.
				 * @param [in] facts Handler presence and source/dest membership.
				 * @return RenameError::None when the rename may be requested.
				 */
				static RenameError ValidateTyped(
					VLNV const& current,
					QString const& vendor,
					QString const& library,
					QString const& name,
					QString const& version,
					RenameLibraryFacts const& facts);

				/*!
				 * Build the dest VLNV using current's IP-XACT type.
				 * Added: 05.11.2026
				 */
				static VLNV BuildDest(
					VLNV const& current,
					QString const& vendor,
					QString const& library,
					QString const& name,
					QString const& version);

				/*!
				 * Resolve two display VLNVs against the Project Library.
				 * Added: 05.11.2026
				 *
				 * Missing options are reported before format errors. Zero matches
				 * is SourceMissing. Two or more IP-XACT types is Ambiguous.
				 *
				 * @param [in] hasCurrent True when -cur-vlnv was present.
				 * @param [in] currentText Value of -cur-vlnv.
				 * @param [in] hasNew True when -new-vlnv was present.
				 * @param [in] newText Value of -new-vlnv.
				 * @param [in] libraryVlnvs Documents currently in the Project Library.
				 * @param [in] hasHandler False when the Project Library handler is missing.
				 */
				static PreparedRename PrepareFromDisplay(
					bool hasCurrent,
					QString const& currentText,
					bool hasNew,
					QString const& newText,
					QList<VLNV> const& libraryVlnvs,
					bool hasHandler);

				/*!
				 * English sentence for a rename error. Empty when error is None.
				 * Added: 05.11.2026
				 */
				static QString Message(RenameError error);
			};
		}
	}
}
