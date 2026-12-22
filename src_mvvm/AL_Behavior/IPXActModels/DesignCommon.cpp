#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignCommon.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		//-----
		// Function: DesignCommon::DesignCommon()
		// Date: 16.12.2026
		// Forwards both handlers to DesignBase.
		//-----
		DesignCommon::DesignCommon(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: DesignBase(projectDesignHandler, projectLibraryHandler)
		{
		}
	}
}
