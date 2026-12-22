#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/IPXActModels/DesignSubPlat1.h>

namespace AL_Behavior
{
	namespace IPXActModels
	{
		//-----
		// Function: DesignSubPlat1::DesignSubPlat1()
		// Date: 16.12.2026
		// Forwards both handlers to DesignBase.
		//-----
		DesignSubPlat1::DesignSubPlat1(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: DesignBase(projectDesignHandler, projectLibraryHandler)
		{
		}
	}
}
