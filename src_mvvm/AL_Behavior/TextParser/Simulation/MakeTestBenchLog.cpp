#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/TextParser/Simulation/MakeTestBenchLog.h>

#include <AL_Comm/Props/AwmProperties.h>

namespace AL_Behavior
{
	namespace TextParser
	{
		namespace Simulation
		{
			MakeTestBenchLog::MakeTestBenchLog()
				: AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog()
			{
			}

			/*
				sample1) ncvlog: *E,EXPLPA (/home/awmroot/bin/AWorldMagic/Project/al00284/CM3_Sample8/designs/Make/chip/chip_for_al_soc/0.1/chip_for_al_soc.v,13|5): expecting a left parenthesis ('(') [12.1.2][7.1(IEEE)].
				sample2) ncvlog: *E,NCUITEM (/home/awmroot/bin/AWorldMagic/Project/al00284/CM3_Sample8/designs/Make/chip/chip_for_al_soc/0.1/chip_for_al_soc.v,13|5): Not a valid compilation unit/global item: 'module/udp instance' [SystemVerilog].
				sample3) ncelab: *E,CUVUNF (/home/awmroot/bin/AWorldMagic/Project/al00284/CM3_Sample12/library/asicland/model/sw_loader_for_flash/1.0/native/hdl/sw_loader_for_flash.v,11|64): Hierarchical name component lookup failed at 'system_for_template_cm3'.
			*/
			bool MakeTestBenchLog::Run_ErrorLine(const QString& lineText, /*OUT*/QString& pathFileName, /*OUT*/int& lineNo, /*OUT*/int& columnNo) const
			{
				QString remoteProjectPath = AwmProperties::Inst()->RemoteProject_Default()->Dir();
				QString localProjectPath = AwmProperties::Inst()->Project_Default()->Dir();

				pathFileName = QString();
				lineNo = -1;
				columnNo = -1;

				// tool (ncvlog|ncelab|...): *E,CODE (filepath,line|column): ...
				QRegularExpression re(QStringLiteral("[a-zA-Z0-9_]+:\\s*\\*E,[^\\s]+\\s+\\(([^)]+),(\\d+)\\|(\\d+)\\):"));
				QRegularExpressionMatch match = re.match(lineText);
				if (match.hasMatch())
				{
					pathFileName = match.captured(1).trimmed();
					if (pathFileName.startsWith(remoteProjectPath)) {

						pathFileName = pathFileName.replace(remoteProjectPath, localProjectPath);
						lineNo = match.captured(2).toInt();
						columnNo = match.captured(3).toInt();

						return true;
					}
				}
				return false;
			}

		} // end of 'namespace Simulation'
	} // end of 'namespace TextParser'
} // end of 'namespace AL_Behavior'
