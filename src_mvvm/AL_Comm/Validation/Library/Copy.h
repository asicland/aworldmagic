#pragma once

#include <AL_Comm/BuildOptionsH.h>
#include <AL_Comm/VLNV.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Library
		{
			//! Project Library VLNV copy failure codes (dialog, shell, Behavior). Added: 05.11.2026
			enum class CopyError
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
				NoAbsDef,
				AbsDestExists,
			};

			/*!
			 * Shell parse result: typed original and new VLNVs, or an error.
			 * Added: 05.11.2026
			 *
			 * Display strings have no IP-XACT type. The type is taken from the
			 * single Project Library document that matches vendor:library:name:version.
			 * Bus abstraction checks are ValidateBusAbs(), not this struct.
			 */
			struct PreparedCopy
			{
				CopyError Error = CopyError::None;
				VLNV Current;
				VLNV Dest;
			};

			/*!
			 * Project Library facts supplied by the caller.
			 * Added: 05.11.2026
			 *
			 * AL_Comm does not link the library handler. Dialog, shell, and Behavior
			 * fill this from the VLNV list before ValidateTyped().
			 */
			struct CopyLibraryFacts
			{
				bool HasHandler = false;
				bool ContainsSource = false;
				bool ContainsDest = false;
			};

			/*!
			 * Bus abstraction copy check. Detail is the colliding dest VLNV display.
			 * Added: 05.11.2026
			 */
			struct CopyBusAbsCheck
			{
				CopyError Error = CopyError::None;
				QString Detail;
			};

			/*!
			 * Shared Project Library copy checks. No widgets and no file writes.
			 * Added: 05.11.2026
			 *
			 * MetroCopyLibraryDialog, Designer Shell prjlib copy, and
			 * ProjectLibraryCopyVlnv all use Message() for the English text.
			 * Colon splitting reuses Rename::ParseDisplayVlnv.
			 */
			class AL_COMM_EXPORT Copy
			{
			public:
				Copy() = delete;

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
				 * Abstraction Definition VLNV that follows a copied Bus.
				 * Added: 05.11.2026
				 *
				 * Type is ABSTRACTIONDEFINITION. Vendor, library, and version come
				 * from the new Bus. Name stays the source abstraction name.
				 */
				static VLNV BusAbsDest(VLNV const& srcAbs, VLNV const& destBus);

				/*!
				 * Fill source and dest membership from a VLNV list.
				 * Added: 05.11.2026
				 *
				 * Source matches type and the four fields. Dest matches the four
				 * fields ignoring case, including a different IP-XACT type.
				 */
				static CopyLibraryFacts FactsFromLibrary(
					VLNV const& current,
					VLNV const& dest,
					QList<VLNV> const& libraryVlnvs,
					bool hasHandler);

				/*!
				 * Check a typed original VLNV and the four new fields.
				 * Added: 05.11.2026
				 *
				 * Empty fields, then unchanged, then unsupported type, then the
				 * handler, source presence, and dest collision.
				 */
				static CopyError ValidateTyped(
					VLNV const& current,
					QString const& vendor,
					QString const& library,
					QString const& name,
					QString const& version,
					CopyLibraryFacts const& facts);

				/*!
				 * Require at least one abstraction and no colliding dest abstraction.
				 * Added: 05.11.2026
				 *
				 * @param [in] destBus New Bus Definition VLNV.
				 * @param [in] sourceAbs Abstraction Definitions of the original Bus.
				 * @param [in] libraryVlnvs Documents currently in the Project Library.
				 */
				static CopyBusAbsCheck ValidateBusAbs(
					VLNV const& destBus,
					QList<VLNV> const& sourceAbs,
					QList<VLNV> const& libraryVlnvs);

				/*!
				 * Resolve two display VLNVs against the Project Library.
				 * Added: 05.11.2026
				 *
				 * Does not check Bus abstraction children. The caller runs
				 * ValidateBusAbs when the resolved type is BUSDEFINITION.
				 */
				static PreparedCopy PrepareFromDisplay(
					bool hasCurrent,
					QString const& currentText,
					bool hasNew,
					QString const& newText,
					QList<VLNV> const& libraryVlnvs,
					bool hasHandler);

				/*!
				 * English sentence for a copy error. Empty when error is None.
				 * Added: 05.11.2026
				 *
				 * AbsDestExists appends detail after the fixed sentence.
				 */
				static QString Message(CopyError error, QString const& detail = QString());
			};
		}
	}
}
