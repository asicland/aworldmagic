#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		/*!
		 * Copy a Project Library Component, Bus Definition, or Abstraction Definition.
		 * Added: 05.11.2026
		 *
		 * Writes a new VLNV through ProjectLibraryHandler. Does not remove the source
		 * and does not rewrite existing Design or library references. Does not touch
		 * widgets. Callers emit the copy signal; Library runs this on a worker thread.
		 * writeModelToFile that adds a tree node runs on the handler thread.
		 */
		class AL_BEHAVIOR_EXPORT ProjectLibraryCopyVlnv
		{
		public:
			ProjectLibraryCopyVlnv() = delete;

			/*!
			 * Copy a Component document and its dependent files.
			 * Added: 05.11.2026
			 *
			 * Bus documents referenced by the Component are not copied.
			 *
			 * @param [in] srcVlnv Original Component VLNV.
			 * @param [in] destVlnv New Component VLNV (same IP-XACT type).
			 * @return True when the dest document was written.
			 */
			static bool CopyComponent(VLNV const& srcVlnv, VLNV const& destVlnv);

			/*!
			 * Copy a Bus Definition and its Abstraction Definitions.
			 * Added: 05.11.2026
			 *
			 * Each AbsDef keeps its name. Vendor, library, and version follow the
			 * new Bus, and busType is set to that Bus. extends on the Bus stays.
			 *
			 * @param [in] srcVlnv Original Bus Definition VLNV.
			 * @param [in] destVlnv New Bus Definition VLNV.
			 * @return True when the Bus and every AbsDef were written.
			 */
			static bool CopyBusDefinition(VLNV const& srcVlnv, VLNV const& destVlnv);

			/*!
			 * Copy one Abstraction Definition. busType stays the original Bus.
			 * Added: 05.11.2026
			 *
			 * @param [in] srcVlnv Original Abstraction Definition VLNV.
			 * @param [in] destVlnv New Abstraction Definition VLNV.
			 * @return True when the dest document was written.
			 */
			static bool CopyAbstractionDefinition(VLNV const& srcVlnv, VLNV const& destVlnv);
		};
	}
}
