#pragma once

#include <AL_Behavior/CurDesign/Base.h>

namespace AL_Behavior
{
	namespace CurDesign
	{
		class Factory;

		/*!
		 * Boundary-bus lookup for the focused design's component.
		 * Added: 17.12.2026
		 *
		 * A boundary bus is a bus interface on that component, including one
		 * that has no hierarchical interconnection. Create instances with Factory.
		 */
		class AL_BEHAVIOR_EXPORT TopIO : public Base
		{
		public:
			//! One boundary-bus query. Added: 17.12.2026
			struct QueryResult
			{
				//! True when the boundary bus was found. Added: 17.12.2026
				bool _Ok = false;
				//! Shell error title, such as Design error. Added: 17.12.2026
				QString _ErrorTitle;
				//! Shell error detail without the title. Added: 17.12.2026
				QString _ErrorDetail;
				//! Stored bus interface name. Added: 17.12.2026
				QString _BusName;
				//! Port map lines. Empty unless includePortMaps is true. Added: 17.12.2026
				QStringList _PortMapLines;
			};

			/*!
			 * Load the focused design and find one component bus interface.
			 * Added: 17.12.2026
			 *
			 * The name match ignores case. BusName is the stored interface name.
			 * Port map lines are collected only when includePortMaps is true.
			 *
			 * @param [in] designVlnv Design VLNV of the focused tab.
			 * @param [in] componentVlnv Component VLNV that owns the boundary buses.
			 * @param [in] busName Requested bus interface name.
			 * @param [in] includePortMaps True to fill PortMapLines.
			 * @return Ok with BusName, or an error title and detail.
			 */
			QueryResult Query(
				VLNV const& designVlnv,
				VLNV const& componentVlnv,
				QString const& busName,
				bool includePortMaps) const;

		private:
			friend class Factory;

			/*!
			 * Store the handlers. Only Factory creates this type.
			 * Added: 17.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 */
			TopIO(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
		};
	}
}
