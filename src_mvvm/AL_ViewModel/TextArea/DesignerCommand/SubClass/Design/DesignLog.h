#pragma once

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			namespace DesignCommand
			{
				/*!
				 * Designer Shell `design log -connection=on|off`.
				 * Added: 05.10.2026
				 *
				 * Dummy only: prints a shell message and does not log connection
				 * selection or store the switch.
				 */
				class DesignLog
				{
				public:
					DesignLog();

					DesignLog(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

					QString Help();

					QPair<int, QString> Execute(int argc, const char* argv[]);
				};
			}
		}
	}
}
