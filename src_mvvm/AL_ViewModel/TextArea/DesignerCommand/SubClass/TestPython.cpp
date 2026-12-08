#include <AL_ViewModel/BuildOptions.h>
#include <AL_ViewModel/TextArea/DesignerCommand/BaseTa.h>
#include <AL_ViewModel/TextArea/DesignerCommand/SubClass/TestPython.h>
#include <AL_Behavior/Factory.h>


namespace AL_ViewModel
{
    namespace TextArea
    {
        namespace DesignerCommand
        {
            TestPython::TestPython(Tcl_Interp* tcl_Interp) :
                Base("testpy", "description testpy", tcl_Interp, Help())
            {

            }

            QString TestPython::Help()
            {
                // Changed: 17.09.2026 — Linux-style Usage help.

                QString helpText = QStringLiteral(
                        "Usage:\n"
                        "  testpy {File Path}\n"
                        "\n"
                        "Run Python Script file.\n");

                return helpText;
            }

            QSharedPointer<ResponseR> TestPython::CmdProc(int argc, const char* argv[])
            {
                QString resultText = QString("[ SYSTEM ] | TestPython | Command executed successfully");
                QSharedPointer<ResponseW> resW(new ResponseW());
                resW->SetValue(TCL_OK);
                resW->SetMsg(resultText);

                QSharedPointer<AL_Interface::BehaviorPython> behavior = AL_Behavior::Python::Factory::TestPython();
                behavior->Run();

                return QSharedPointer<ResponseR>(new ResponseR(resW));
            }

            void TestPython::CmdDeleteProc()
            {

            }

        }
    }
}

