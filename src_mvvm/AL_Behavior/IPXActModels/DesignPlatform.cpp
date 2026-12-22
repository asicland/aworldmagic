#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignPlatform.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		//-----
		// Function: DesignPlatform::DesignPlatform()
		// Date: 16.12.2026
		// Forwards both handlers to DesignBase.
		//-----
		DesignPlatform::DesignPlatform(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: DesignBase(projectDesignHandler, projectLibraryHandler)
		{
		}
	}
}
