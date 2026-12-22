#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/CurDesign/TopIO.h>

namespace AL_Behavior
{
	namespace CurDesign
	{
		//-----
		// Function: Factory::CreateTopIO()
		// Date: 17.12.2026
		// Returns TopIO. The caller owns the instance.
		//-----
		QSharedPointer<TopIO> Factory::CreateTopIO(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
		{
			return QSharedPointer<TopIO>(
				new TopIO(projectDesignHandler, projectLibraryHandler));
		}
	}
}
