#pragma once

#include <AL_Comm/BuildOptionsH.h>

namespace AL_Comm
{
	namespace Validation
	{
		namespace Design
		{
			//! New Design field / rule failure codes (Dialog + Designer Shell SSOT). Added: 17.09.2026
			enum class CreateError
			{
				None = 0,
				ProjectNotOpen,
				VendorEmpty,
				VendorIllegalChars,
				LibraryEmpty,
				LibraryNotAllowed,
				NameEmpty,
				NameIllegalChars,
				VersionEmpty,
				VersionIllegalChars,
				ComponentOccupied,
			};

			//! Inputs for Create::Validate (trimmed by caller). Added: 17.09.2026
			struct CreateInput
			{
				QString Vendor;
				QString Library;
				QString Name;
				QString Version;
				//! When false, skip designs_vlnv occupied check. Added: 17.09.2026
				bool CheckOccupied = true;
				//! When false, skip project-open check (tests). Added: 17.09.2026
				bool CheckProjectOpen = true;
			};

			/*!
			 * Static New Design validation (no threads / QObject).
			 * Added: 17.09.2026
			 *
			 * Shared by MetroNewDesignDialog inline errors and Designer Shell
			 * `design create -key=value`.
			 */
			class AL_COMM_EXPORT Create
			{
			public:
				Create() = delete;

				/*!
				 * Changed: 22.10.2026 — Also allows subplat0 and subplat1.
				 * Library must be system, chip, platform, subplat0, or subplat1
				 * (case-insensitive).
				 * Added: 17.09.2026
				 */
				static bool IsAllowedLibrary(QString const& library);

				/*!
				 * Lowercase trimmed library when allowed; else empty.
				 * Added: 17.09.2026
				 */
				static QString NormalizeLibrary(QString const& library);

				/*!
				 * Design Wrapper library must be subplat0 or subplat1 (case-insensitive).
				 * Added: 27.10.2026
				 */
				static bool IsWrapperLibrary(QString const& library);

				/*!
				 * Lowercase trimmed library when it is a Design Wrapper library; else empty.
				 * Added: 27.10.2026
				 */
				static QString NormalizeWrapperLibrary(QString const& library);

				/*!
				 * English refusal when the Design Wrapper library is not subplat0 or subplat1.
				 * Added: 27.10.2026
				 */
				static QString WrapperLibraryNotAllowedMessage();

				/*!
				 * Whether a component library may be instantiated in the open design.
				 * Added: 22.10.2026
				 *
				 * chip, platform, subplat0, and subplat1 are allowed only in the parent
				 * design library (system, chip, platform, subplat0). system cannot be
				 * instantiated. Any other library stays allowed.
				 *
				 * @param [in] childLibrary Library of the dragged component.
				 * @param [in] parentLibrary Library of the open design component.
				 * @return True when the drop may create an instance.
				 */
				static bool CanInstantiateInParent(QString const& childLibrary, QString const& parentLibrary);

				/*!
				 * English refusal when CanInstantiateInParent is false. Empty otherwise.
				 * Added: 22.10.2026
				 *
				 * @param [in] childLibrary Library of the dragged component.
				 * @param [in] parentLibrary Library of the open design component.
				 * @return Refusal text, or empty when the drop is allowed.
				 */
				static QString InstantiateDeniedMessage(QString const& childLibrary, QString const& parentLibrary);

				/*!
				 * Absolute designs_vlnv path for the Component VLNV.
				 * Added: 17.09.2026
				 */
				static QString BuildDestinationDesignPath(
					QString const& vendor,
					QString const& library,
					QString const& name,
					QString const& version);

				/*!
				 * COMPONENT VLNV from validated fields (library normalized).
				 * Added: 17.09.2026
				 */
				static VLNV BuildComponentVlnv(CreateInput const& input);

				/*!
				 * First failing rule; CreateError::None on success.
				 * Added: 17.09.2026
				 */
				static CreateError Validate(CreateInput const& input);

				/*!
				 * English message SSOT (no tr).
				 * Added: 17.09.2026
				 */
				static QString Message(CreateError error);
			};

		} // namespace Design
	} // namespace Validation
} // namespace AL_Comm
