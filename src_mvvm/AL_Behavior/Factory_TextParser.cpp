#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/TextParser/Simulation/TestCaseBuildLog.h>
#include <AL_Behavior/TextParser/Simulation/MakeTestBenchLog.h>
#include <AL_Behavior/TextParser/Simulation/TestCaseRegressionLog.h>

namespace AL_Behavior
{
	namespace TextParser
	{
		QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog> Factory::SimulationTestCaseBuildLog()
		{
			return QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog>(new AL_Behavior::TextParser::Simulation::TestCaseBuildLog());
		}

		QSharedPointer<AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog> Factory::SimulationMakeTestBenchLog()
		{
			return QSharedPointer<AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog>(new AL_Behavior::TextParser::Simulation::MakeTestBenchLog());
		}

		QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTestCaseRegressionLog> Factory::SimulationTestCaseRegressionLog()
		{
			return QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTestCaseRegressionLog>(new AL_Behavior::TextParser::Simulation::TestCaseRegressionLog());
		}
	}
}
