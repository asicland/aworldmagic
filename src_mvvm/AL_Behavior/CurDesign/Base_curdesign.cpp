#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/CurDesign/Base.h>

namespace AL_Behavior
{
	namespace CurDesign
	{
		//-----
		// Function: Base::Base()
		// Date: 17.12.2026
		// Stores the handlers used by derived focused-design queries.
		//-----
		Base::Base(
			QSharedPointer<AL_KactusAPI::ProjectDesignHandler> projectDesignHandler,
			QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler)
			: _ProjectDesignHandler(projectDesignHandler)
			, _ProjectLibraryHandler(projectLibraryHandler)
		{
		}

		//-----
		// Function: Base::~Base()
		// Date: 17.12.2026
		// Out-of-line pure virtual destructor. Derived types can be deleted through Base.
		//-----
		Base::~Base() = default;
	}
}
