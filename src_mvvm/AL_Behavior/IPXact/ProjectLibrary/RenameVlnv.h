#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
	namespace IPXact
	{
		/*!
		 * Rename a Project Library Component, Bus Definition, or Abstraction Definition.
		 * Added: 05.11.2026
		 *
		 * Writes XML through ProjectLibraryHandler and ProjectDesignHandler only.
		 * Does not touch widgets. Callers emit the rename signal; Library runs this
		 * on a worker thread. Open diagrams are left unchanged.
		 */
		class AL_BEHAVIOR_EXPORT ProjectLibraryRename
		{
		public:
			ProjectLibraryRename() = delete;

			/*!
			 * Rename a Component. Project Library Design componentRef is always updated.
			 * Added: 05.11.2026
			 *
			 * @param [in] srcVlnv Current Component VLNV.
			 * @param [in] destVlnv New Component VLNV (same IP-XACT type).
			 * @param [in] updateProjectDesign When true, rewrite Project Design componentRef.
			 * @return True when dest is written, references are updated, and src is removed.
			 */
			static bool RenameComponent(
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool updateProjectDesign);

			/*!
			 * Rename a Bus Definition. Does not change a paired Abstraction Definition VLNV.
			 * Added: 05.11.2026
			 *
			 * Always rewrites BusDefinition extends, AbstractionDefinition busType, and
			 * Component busType. Design scans run only for the flags that are true.
			 *
			 * @param [in] srcVlnv Current Bus Definition VLNV.
			 * @param [in] destVlnv New Bus Definition VLNV.
			 * @param [in] updateProjectDesign Scan Project Design when true.
			 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
			 * @return True when the source VLNV was removed after every write succeeded.
			 */
			static bool RenameBusDefinition(
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign);

			/*!
			 * Rename an Abstraction Definition. busType on the renamed document is kept.
			 * Added: 05.11.2026
			 *
			 * Always rewrites AbstractionDefinition extends and Component abstractionRef.
			 * Design scans run only for the flags that are true.
			 *
			 * @param [in] srcVlnv Current Abstraction Definition VLNV.
			 * @param [in] destVlnv New Abstraction Definition VLNV.
			 * @param [in] updateProjectDesign Scan Project Design when true.
			 * @param [in] updateProjectLibraryDesign Scan Project Library Design when true.
			 * @return True when the source VLNV was removed after every write succeeded.
			 */
			static bool RenameAbstractionDefinition(
				VLNV const& srcVlnv,
				VLNV const& destVlnv,
				bool updateProjectDesign,
				bool updateProjectLibraryDesign);
		};
	}
}
