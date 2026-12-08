#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewsDisplay.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignViewsDisplay.h>

namespace AL_ViewModel
{
	namespace TextArea
	{
		namespace DesignerCommand
		{
			namespace DesignCommand
			{
				namespace
				{
					//! True when Project_Default Dir is non-empty. Added: 12.10.2026
					bool IsProjectOpen()
					{
						auto prj = AwmProperties::Inst()->Project_Default();
						return prj && !prj->Dir().trimmed().isEmpty();
					}
				}

				DesignViewsDisplay::DesignViewsDisplay()
				{
				}

				DesignViewsDisplay::DesignViewsDisplay(
					Tcl_Interp* tcl_Interp,
					QSharedPointer<AL_Interface::ModelMain> modelMain)
					: _ModelMain(modelMain)
				{
					Q_UNUSED(tcl_Interp)
				}

				//-----
				// Function: DesignViewsDisplay::ViewsHelp()
				// Changed: 12.10.2026 — List design views files next to display.
				// Date: 12.10.2026
				// Usage for the design views command group.
				//-----
				QString DesignViewsDisplay::ViewsHelp()
				{
					return QStringLiteral(
						"Usage:\n"
						"  design views display -vendor=VENDOR -library=LIB -name=NAME -version=VER\n"
						"  design views display -vendor=VENDOR -library=LIB -name=NAME -version=VER -recursive\n"
						"  design views files -vendor=VENDOR -library=LIB -name=NAME -version=VER -view_name=VIEW\n"
						"  design views files -vendor=VENDOR -library=LIB -name=NAME -version=VER -view_name=VIEW -recursive\n"
						"\n"
						"View commands for a Project Design component.\n"
						"Type \"help design views display\" or \"help design views files\" for details.\n");
				}

				//-----
				// Function: DesignViewsDisplay::Help()
				// Date: 12.10.2026
				// Usage for design views display.
				//-----
				QString DesignViewsDisplay::Help()
				{
					return QStringLiteral(
						"Usage:\n"
						"  design views display -vendor=VENDOR -library=LIB -name=NAME -version=VER\n"
						"  design views display -vendor=VENDOR -library=LIB -name=NAME -version=VER -recursive\n"
						"\n"
						"Print the view names of a Project Design component.\n"
						"The component must already exist in the open project's design library.\n"
						"-recursive also lists component instances inside each hierarchical view\n"
						"and the view name selected for each instance.\n"
						"-recursive is a flag and does not take a value.\n"
						"\n"
						"Examples:\n"
						"  design views display -vendor=asicland -library=system -name=soc -version=1.0\n"
						"  design views display -vendor=asicland -library=system -name=soc -version=1.0 -recursive");
				}

				//-----
				// Function: DesignViewsDisplay::Execute()
				// Date: 12.10.2026
				// Parse VLNV options and print ViewsDisplay text.
				//-----
				QPair<int, QString> DesignViewsDisplay::Execute(int argc, const char* argv[])
				{
					if (argc < 3
						|| QString::fromUtf8(argv[1]) != QStringLiteral("views")
						|| QString::fromUtf8(argv[2]) != QStringLiteral("display"))
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Views Display: too few or many arguments.\n"
								"Type \"help design views display\" or \"? design views display\".")
						};
					}

					if (!IsProjectOpen()
						|| !_ModelMain
						|| !_ModelMain->ModelProject()
						|| !_ModelMain->ModelProject()->GetProjectDesignHandler())
					{
						return {
							TCL_ERROR,
							QStringLiteral("Design Views Display: no project is open.")
						};
					}

					static QSet<QString> const allowedKeys = {
						QStringLiteral("vendor"),
						QStringLiteral("library"),
						QStringLiteral("name"),
						QStringLiteral("version"),
					};
					static QSet<QString> const flagKeys = {
						QStringLiteral("recursive"),
					};
					DashParseResult const dash =
						ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys, flagKeys);
					if (!dash.Ok)
					{
						return { TCL_ERROR, QStringLiteral("Design Views Display: %1").arg(dash.Error) };
					}

					QString const vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
					QString const library = dash.Values.value(QStringLiteral("library")).trimmed();
					QString const name = dash.Values.value(QStringLiteral("name")).trimmed();
					QString const version = dash.Values.value(QStringLiteral("version")).trimmed();
					if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty())
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Views Display: -vendor/-library/-name/-version are required.\n"
								"Type \"help design views display\" or \"? design views display\".")
						};
					}

					// Bare -recursive stores "true". Added: 12.10.2026
					bool const recursive =
						dash.Values.value(QStringLiteral("recursive")) == QStringLiteral("true");

					VLNV const componentVlnv(VLNV::COMPONENT, vendor, library, name, version);
					AL_Behavior::IPXact::ProjectDesign::ViewsDisplay display(
						_ModelMain->ModelProject()->GetProjectDesignHandler());
					AL_Behavior::IPXact::ProjectDesign::ViewsDisplayResult const result =
						display.Run(componentVlnv, recursive);
					return { result.Ok ? TCL_OK : TCL_ERROR, result.Text };
				}
			}
		}
	}
}
