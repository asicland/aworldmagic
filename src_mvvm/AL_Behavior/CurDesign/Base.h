#pragma once

#include <AL_Behavior/BuildOptionsH.h>

namespace AL_Behavior
{
	namespace CurDesign
	{
		/*!
		 * Shared handlers for the focused design behaviors.
		 * Added: 17.12.2026
		 *
		 * The class cannot be constructed except by a derived type.
		 * Project design and project library handlers are stored for later reads.
		 */
		class AL_BEHAVIOR_EXPORT Base
		{
		public:
			virtual ~Base() = 0;

		protected:
			/*!
			 * Store the handlers used to open the focused design and its component.
			 * Added: 17.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 */
			Base(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);

			//! Open design cache. Added: 17.12.2026
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> _ProjectDesignHandler;
			//! Project library. Added: 17.12.2026
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> _ProjectLibraryHandler;
		};
	}
}
