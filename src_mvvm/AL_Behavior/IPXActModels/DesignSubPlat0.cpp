#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignSubPlat0.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		//-----
		// Function: DesignSubPlat0::DesignSubPlat0()
		// Date: 16.12.2026
		// Forwards both handlers to DesignBase.
		//-----
		DesignSubPlat0::DesignSubPlat0(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: DesignBase(projectDesignHandler, projectLibraryHandler)
		{
		}
	}
}
