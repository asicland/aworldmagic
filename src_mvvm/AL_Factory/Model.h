#pragma once

#include <AL_Factory/BuildOptionsH.h>
#include <AL_Interface/Model.h>

namespace AL_Factory
{
	class AL_FACTORY_EXPORT Model
	{
	public:
		static QSharedPointer<AL_Interface::ModelMain> Main();
	};

}