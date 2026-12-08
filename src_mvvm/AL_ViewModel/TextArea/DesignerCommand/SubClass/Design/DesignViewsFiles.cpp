#include <AL_ViewModel/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/IPXact/ProjectDesign/ViewFileList.h>

#include <AL_ViewModel/TextArea/DesignerCommand/ArgParse.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignViewsFiles.h>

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

					//! One File::name() per line. Added: 12.10.2026
					QString FileNamesText(
						QList<QSharedPointer<AL_IPXACTModels::File const>> const& files)
					{
						QStringList lines;
						for (QSharedPointer<AL_IPXACTModels::File const> const& file : files)
						{
							if (file)
							{
								lines.append(file->name());
							}
						}
						// Changed: 12.10.2026 — No files returns a non-null empty string.
						// QStringList::join() on an empty list is a null QString, and the
						// shell treats a missing result string as a command failure.
						if (lines.isEmpty())
						{
							return QString("");
						}
						return lines.join(QStringLiteral("\n"));
					}
				}

				DesignViewsFiles::DesignViewsFiles()
				{
				}

				DesignViewsFiles::DesignViewsFiles(
					Tcl_Interp* tcl_Interp,
					QSharedPointer<AL_Interface::ModelMain> modelMain)
					: _ModelMain(modelMain)
				{
					Q_UNUSED(tcl_Interp)
				}

				//-----
				// Function: DesignViewsFiles::Help()
				// Date: 12.10.2026
				// Usage for design views files.
				//-----
				QString DesignViewsFiles::Help()
				{
					return QStringLiteral(
						"Usage:\n"
						"  design views files -vendor=VENDOR -library=LIB -name=NAME -version=VER -view_name=VIEW\n"
						"  design views files -vendor=VENDOR -library=LIB -name=NAME -version=VER -view_name=VIEW -recursive\n"
						"\n"
						"Print the file names of one Project Design component view.\n"
						"Files come from that view's component instantiation file sets.\n"
						"-recursive also prints files of component instances under that view.\n"
						"-view_name is required. -recursive is a flag and does not take a value.\n"
						"\n"
						"Examples:\n"
						"  design views files -vendor=asicland -library=system -name=soc -version=1.0 -view_name=rtl\n"
						"  design views files -vendor=asicland -library=system -name=soc -version=1.0 -view_name=rtl -recursive");
				}

				//-----
				// Function: DesignViewsFiles::Execute()
				// Date: 12.10.2026
				// Parse VLNV and view options and print ViewFileList file names.
				//-----
				QPair<int, QString> DesignViewsFiles::Execute(int argc, const char* argv[])
				{
					if (argc < 3
						|| QString::fromUtf8(argv[1]) != QStringLiteral("views")
						|| QString::fromUtf8(argv[2]) != QStringLiteral("files"))
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Views Files: too few or many arguments.\n"
								"Type \"help design views files\" or \"? design views files\".")
						};
					}

					if (!IsProjectOpen()
						|| !_ModelMain
						|| !_ModelMain->ModelProject()
						|| !_ModelMain->ModelProject()->GetProjectDesignHandler()
						|| !_ModelMain->ModelProject()->GetProjectLibraryHandler())
					{
						return {
							TCL_ERROR,
							QStringLiteral("Design Views Files: no project is open.")
						};
					}

					static QSet<QString> const allowedKeys = {
						QStringLiteral("vendor"),
						QStringLiteral("library"),
						QStringLiteral("name"),
						QStringLiteral("version"),
						QStringLiteral("view_name"),
					};
					static QSet<QString> const flagKeys = {
						QStringLiteral("recursive"),
					};
					DashParseResult const dash =
						ArgParse::ParseDashKeyValues(argc, argv, 3, allowedKeys, flagKeys);
					if (!dash.Ok)
					{
						return { TCL_ERROR, QStringLiteral("Design Views Files: %1").arg(dash.Error) };
					}

					QString const vendor = dash.Values.value(QStringLiteral("vendor")).trimmed();
					QString const library = dash.Values.value(QStringLiteral("library")).trimmed();
					QString const name = dash.Values.value(QStringLiteral("name")).trimmed();
					QString const version = dash.Values.value(QStringLiteral("version")).trimmed();
					QString const viewName = dash.Values.value(QStringLiteral("view_name")).trimmed();
					if (vendor.isEmpty() || library.isEmpty() || name.isEmpty() || version.isEmpty() || viewName.isEmpty())
					{
						return {
							TCL_ERROR,
							QStringLiteral(
								"Design Views Files: -vendor/-library/-name/-version/-view_name are required.\n"
								"Type \"help design views files\" or \"? design views files\".")
						};
					}

					bool const recursive =
						dash.Values.value(QStringLiteral("recursive")) == QStringLiteral("true");

					VLNV const componentVlnv(VLNV::COMPONENT, vendor, library, name, version);
					AL_Behavior::IPXact::ProjectDesign::ViewFileList fileList(
						_ModelMain->ModelProject()->GetProjectDesignHandler(),
						_ModelMain->ModelProject()->GetProjectLibraryHandler(),
						componentVlnv,
						viewName);
					AL_Behavior::IPXact::ProjectDesign::ViewFileListResult const result =
						recursive ? fileList.AllFileList() : fileList.RootFileList();
					if (!result.Ok)
					{
						return { TCL_ERROR, result.Error };
					}
					return { TCL_OK, FileNamesText(result.Files) };
				}
			}
		}
	}
}
