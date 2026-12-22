#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignSystem.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		//-----
		// Function: DesignSystem::DesignSystem()
		// Date: 16.12.2026
		// Forwards both handlers to DesignBase.
		//-----
		DesignSystem::DesignSystem(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: DesignBase(projectDesignHandler, projectLibraryHandler)
		{
		}
	}
}
