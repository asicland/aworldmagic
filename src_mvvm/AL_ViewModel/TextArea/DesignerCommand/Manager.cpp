#include <AL_ViewModel/BuildOptions.h>

#include <AL_ViewModel/TextArea/DesignerCommand/Manager.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/AddTop.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/AutoTop.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Close.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Connect.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/DebugTcl.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Reload.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Open.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PutLib.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Save.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/SaveAll.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TestPython.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/GlobalLibrary/GlobalLibrary.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Project/Project.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/PrjLib/PrjLib.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Design/DesignCmd.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/System/System.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sim/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Sdc/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/CurDesign/Base.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Settings/Settings.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Help/HelpCommand.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/HDL/HDL.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/IPXAct/IPXAct.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/ComponentEditor/ComponentEditor.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Client/Base_cli.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TextEditor/TextEditor.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Synthesis/Base_syn.h>

#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/Run/Run.h>



namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            //-----
            // Function: Manager::~Manager()
            // Date: 07.11.2026
            // Tcl_DeleteInterp runs while command objects and this Manager are alive,
            // because their delete callbacks use those pointers. The command list is
            // cleared after the interpreter is gone.
            //-----
            Manager::~Manager()
            {
                if (_TCL_Interp != nullptr)
                {
                    Tcl_DeleteInterp(_TCL_Interp);
                    _TCL_Interp = nullptr;
                }

                _List.clear();
            }

            Manager::Manager(QSharedPointer<AL_Interface::ModelMain> modelMain)
            {
                _ModelMain = modelMain;

                _TCL_Interp = Tcl_CreateInterp();
                Tcl_Init(_TCL_Interp);

                // File
                //this->InitCommand(QSharedPointer<Base>(new Open(_TCL_Interp)));
                //this->InitCommand(QSharedPointer<Base>(new Close(_TCL_Interp)));
                //this->InitCommand(QSharedPointer<Base>(new Save(_TCL_Interp)));
                //this->InitCommand(QSharedPointer<Base>(new SaveAll(_TCL_Interp)));
                //this->InitCommand(QSharedPointer<Base>(new Reload(_TCL_Interp)));

                this->InitCommand(QSharedPointer<Base>(new GlobalLibrary(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new Project(_TCL_Interp, modelMain)));
                // Changed: 05.11.2026 — Register prjlib. rename emits the Project Library rename signals.
                this->InitCommand(QSharedPointer<Base>(new PrjLib(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new Design(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new System(_TCL_Interp, modelMain)));
                // Changed: 12.12.2026 — Register Sdc::Base. filelist is its subcommand.
                // Changed: 19.11.2026 — Register Sim::Base. tc, tb, and regression are its subcommands.
                // Changed: 14.11.2026 — Register sim testcase filename before help so the command list includes it.
                this->InitCommand(QSharedPointer<Base>(new Sim::Base(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new Sdc::Base(_TCL_Interp, modelMain)));
                // Changed: 17.12.2026 — Register CurDesign::Base. vlnv, adhoc_connection, and bus_connection are its subcommands.
                this->InitCommand(QSharedPointer<Base>(new CurDesign::Base(_TCL_Interp, modelMain)));
                // Changed: 05.10.2026 — Register settings file_types -gui.
                this->InitCommand(QSharedPointer<Base>(new Settings(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new HDL(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new IPXAct(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new ComponentEditor(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new TextEditor(_TCL_Interp, modelMain)));
                this->InitCommand(QSharedPointer<Base>(new Client::Base(_TCL_Interp, modelMain)));

                // Schematic Editor
                //this->InitCommand(QSharedPointer<Base>(new AddTop(_TCL_Interp, modelMain)));
                //this->InitCommand(QSharedPointer<Base>(new AutoTop(_TCL_Interp, modelMain)));
                //this->InitCommand(QSharedPointer<Base>(new Connect(_TCL_Interp, modelMain)));
                //this->InitCommand(QSharedPointer<Base>(new PutLib(_TCL_Interp, modelMain)));

                // NOTE : Need to change those commands as these command set.
                //      : Schematic
                //      : - SchematicHelp
                //      : - SchematicOpen
                //      : - SchematicAdd (block, topio)
                //      : - SchematicAutoTop
                //      : - SchematicConnect (single, all)
                //      : - SchematicWire (hide, show) (single, all)

                // Run
                //this->InitCommand(QSharedPointer<Base>(new Run(_TCL_Interp, modelMain)));

                // Debug
                this->InitCommand(QSharedPointer<Base>(new DebugTcl(_TCL_Interp)));
                //this->InitCommand(QSharedPointer<Base>(new TestPython(_TCL_Interp)));

                // Changed: 05.10.2026 — help/? are a Base command, registered last so the list includes every command.
                QSharedPointer<HelpCommand> helpCommand(new HelpCommand(_TCL_Interp, modelMain));
                this->InitCommand(helpCommand);
                helpCommand->SetCommandList(&_List);

                Tcl_CreateCommand(_TCL_Interp, "puts", Tcl_Replace_Original_Puts, this, NULL);
            }

            int Manager::Tcl_Replace_Original_Puts(void* clientData, Tcl_Interp* interp, int argc, const char* argv[])
            {
                Manager* pObj = (Manager*)clientData;
                return pObj->Tcl_Replacement_Puts(interp, argc, argv);
            }

            int Manager::Tcl_Replacement_Puts(Tcl_Interp* interp, int argc, const char* argv[])
            {
                if (argc < 2)
                {
                    Tcl_SetResult(interp, const_cast<char*>("wrong # args: puts string"), TCL_STATIC);

                    return TCL_ERROR;
                }

                QByteArray resultBytes = argv[argc - 1];

                Tcl_Obj* resultObj = Tcl_NewStringObj(resultBytes.constData(), resultBytes.size());
                _TCL_Obj = resultObj;
                Tcl_SetObjResult(_TCL_Interp, resultObj);

                return TCL_OK;
            }

            void Manager::InitCommand(QSharedPointer<Base> cmd)
            {
                _List.append(cmd);
            }

            QSharedPointer<ResponseR> Manager::Execute(const QString& command)
            {
                QSharedPointer<ResponseR> resR;
                QSharedPointer<ResponseW> resW(new ResponseW());
                QString firstCmd;
                
                // Strip optional designer-shell '#' prefix, then normalize case-insensitive command word.
                QString trimmedCmd = command.trimmed();
                if (trimmedCmd.startsWith(QLatin1Char('#')))
                    trimmedCmd = trimmedCmd.mid(1).trimmed();

                QString normalizedCommand = trimmedCmd;

                // Extract the first word (command name) and convert to lowercase
                QStringList parts = trimmedCmd.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
                if (!parts.isEmpty()) {
                    // Convert command name to lowercase
                    firstCmd = parts[0];
                    parts[0] = parts[0].toLower();
                    // Reconstruct the command string
                    normalizedCommand = parts.join(" ");
                }

                char* inputValue = new char[normalizedCommand.length() + 16];
                strcpy(inputValue, normalizedCommand.toStdString().c_str());
                int ret = Tcl_Eval(_TCL_Interp, inputValue);
                delete[] inputValue;

                if (ret >= TCL_OK) 
                {
                    // Get the result string from TCL interpreter
                    const char* result = Tcl_GetStringResult(_TCL_Interp);

                    if (result && strlen(result) > 0) 
                    {
                        QString reportString = QString::fromUtf8(result);

                        resW->SetValue(ret);
                        resW->SetMsg(reportString);

                        resR = QSharedPointer<ResponseR>(new ResponseR(resW));
                    }
                    // Changed: 12.10.2026 — TCL_OK with an empty result is a successful
                    // empty response. Do not turn that into "fail to receive response".
                    else if (ret == TCL_OK)
                    {
                        resW->SetValue(TCL_OK);
                        resW->SetMsg(QString(""));
                        resR = QSharedPointer<ResponseR>(new ResponseR(resW));
                    }
                    else
                    {
                        resR = QSharedPointer<ResponseR>(new ResponseR(TCL_ERROR, QString("[ ERROR ] | Shell | Invalid Operation : %1\n    : Although command found, fail to receive response.").arg(firstCmd)));
                        Q_ASSERT(true);
                    }
                }
                else
                {
                    resR = QSharedPointer<ResponseR>(new ResponseR(TCL_ERROR, QString("[ ERROR ] | Shell | Unknown Command : %1").arg(firstCmd)));
                }
            
                return resR;
            }
        } // end of 'namespace DesignerCommand'
    }
}

