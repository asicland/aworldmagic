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
				 * Designer Shell `design create` (Metro New Design / Busy Concurrent).
				 * Added: 17.09.2026
				 *
				 * Unlike project create, refuses to emit signals when no project is open.
				 */
				class DesignCreate
				{
				public:
					DesignCreate();

					DesignCreate(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

					QString Help();

					QPair<int, QString> Execute(int argc, const char* argv[]);
				};
			}
		}
	}
}
