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
				 * Designer Shell `design views files`.
				 * Added: 12.10.2026
				 *
				 * Parses VLNV options, -view_name, and an optional -recursive flag,
				 * then prints file names from ViewFileList.
				 */
				class DesignViewsFiles
				{
				public:
					DesignViewsFiles();

					DesignViewsFiles(
						Tcl_Interp* tcl_Interp,
						QSharedPointer<AL_Interface::ModelMain> modelMain);

					/*!
					 * Usage for `design views files`.
					 * Added: 12.10.2026
					 */
					QString Help();

					QPair<int, QString> Execute(int argc, const char* argv[]);

				private:
					//! Open project, used to obtain the design and library handlers. Added: 12.10.2026
					QSharedPointer<AL_Interface::ModelMain> _ModelMain;
				};
			}
		}
	}
}
