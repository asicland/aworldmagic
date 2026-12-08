#pragma once

#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			class Manager;

			/*!
			 * Top-level Designer Shell `design` command set.
			 * Added: 17.09.2026
			 *
			 * File is DesignCmd.* (not Design.cpp) to avoid MSVC object-name clash
			 * with AL_ViewModel/Project/Design.cpp.
			 */
			class Design : public Base
			{
				friend class Manager;

			public:
				QString Help();

			private:
				Design(Tcl_Interp* tcl_Interp, QSharedPointer<AL_Interface::ModelMain> modelMain);

				Tcl_Interp* _TCL_Interp;
				QSharedPointer<AL_Interface::ModelMain> _ModelMain;
				QPair<int, QString> _Result;

			protected:
				virtual QSharedPointer<ResponseR> CmdProc(int argc, const char* argv[]) override;
				virtual void CmdDeleteProc() override;
			};
		}
	}
}
