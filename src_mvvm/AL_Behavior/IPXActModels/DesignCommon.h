#pragma once

#include <AL_Behavior/IPXActModels/DesignBase.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		/*!
		 * Design behavior used by commands that are not tied to one hierarchy kind.
		 * Added: 16.12.2026
		 */
		class AL_BEHAVIOR_EXPORT DesignCommon : public DesignBase
		{
		public:
			/*!
			 * Store the design and library handlers.
			 * Added: 16.12.2026
			 *
			 * @param [in] projectDesignHandler Handler that owns the open design models.
			 * @param [in] projectLibraryHandler Handler that owns the project library.
			 */
			DesignCommon(
				QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler);
		};
	}
}
