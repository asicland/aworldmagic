#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior_TextParser.h>

namespace AL_Behavior
{
	namespace TextParser
	{
		namespace Simulation
		{
			class AL_BEHAVIOR_EXPORT MakeTestBenchLog : public AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog
			{
			public:
				explicit MakeTestBenchLog();

				bool Run_ErrorLine(const QString& lineText, QString& fileName, int& lineNo, int& columnNo) const override;
			};
		}
	}
}
