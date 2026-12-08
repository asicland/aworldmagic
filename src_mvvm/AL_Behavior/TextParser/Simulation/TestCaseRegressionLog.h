#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior_TextParser.h>

namespace AL_Behavior
{
	namespace TextParser
	{
		namespace Simulation
		{
			class AL_BEHAVIOR_EXPORT TestCaseRegressionLog : public AL_Interface::BehaviorTextParser_SimulationTestCaseRegressionLog
			{
			public:
				explicit TestCaseRegressionLog();
			};
		}
	}
}
