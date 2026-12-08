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
				 * Designer Shell `design views display`.
				 * Added: 12.10.2026
				 *
				 * Parses VLNV options and an optional -recursive flag, then prints
				 * the text returned by AL_Behavior::IPXact::ProjectDesign::ViewsDisplay.
				 */
				class DesignViewsDisplay
				{
				public:
					DesignViewsDisplay();

					DesignViewsDisplay(
						Tcl_Interp* tcl_Interp,
						QSharedPointer<AL_Interface::ModelMain> modelMain);

					/*!
					 * Usage for `design views` without a further verb.
					 * Added: 12.10.2026
					 */
					QString ViewsHelp();

					/*!
					 * Usage for `design views display`.
					 * Added: 12.10.2026
					 */
					QString Help();

					QPair<int, QString> Execute(int argc, const char* argv[]);

				private:
					//! Open project, used to obtain ProjectDesignHandler. Added: 12.10.2026
					QSharedPointer<AL_Interface::ModelMain> _ModelMain;
				};
			}
		}
	}
}
