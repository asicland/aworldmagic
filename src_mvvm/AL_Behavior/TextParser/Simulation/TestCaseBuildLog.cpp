#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/TextParser/Simulation/TestCaseBuildLog.h>

namespace AL_Behavior
{
	namespace TextParser
	{
		namespace Simulation
		{
			TestCaseBuildLog::TestCaseBuildLog()
				: AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog()
			{
			}

			bool TestCaseBuildLog::Run_ErrorLine(const QString& lineText, QString& fileName, int& lineNo, int& columnNo) const
			{
				fileName = QString();
				lineNo = -1;
				columnNo = -1;

				if (!lineText.contains("error:"))
					return false;

				// GCC/Clang format: "file:line:column: error: ..."  e.g. "./main.c:10:7: error: ..."
				QRegularExpression re(QStringLiteral("^(.*):(\\d+):(\\d+):.*error:"));
				QRegularExpressionMatch match = re.match(lineText);
				if (match.hasMatch())
				{
					fileName = match.captured(1).trimmed();
					lineNo = match.captured(2).toInt();
					columnNo = match.captured(3).toInt();
					return true;
				}
				return false;
			}
		}
	}
}
