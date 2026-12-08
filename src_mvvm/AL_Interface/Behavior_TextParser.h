#pragma once

namespace AL_Interface
{
	class AL_INTERFACE_EXPORT BehaviorTextParser {

	public:
		explicit BehaviorTextParser();

	};

	class AL_INTERFACE_EXPORT BehaviorTextParser_SimulationTextCaseBuildLog : public BehaviorTextParser {
	
	public:
		explicit BehaviorTextParser_SimulationTextCaseBuildLog();

	public:
		virtual bool Run_ErrorLine(const QString& lineText, /*OUT*/QString& fileName, /*OUT*/int& lineNo, /*OUT*/int &columnNo) const = 0;
	};

	class AL_INTERFACE_EXPORT BehaviorTextParser_SimulationMakeTestBenchLog : public BehaviorTextParser {

	public:
		explicit BehaviorTextParser_SimulationMakeTestBenchLog();

		virtual bool Run_ErrorLine(const QString& lineText, /*OUT*/QString& fileName, /*OUT*/int& lineNo, /*OUT*/int& columnNo) const = 0;
	};

	class AL_INTERFACE_EXPORT BehaviorTextParser_SimulationTestCaseRegressionLog : public BehaviorTextParser {

	public:
		explicit BehaviorTextParser_SimulationTestCaseRegressionLog();

	};

} // end of 'namespace AL_Interface'

