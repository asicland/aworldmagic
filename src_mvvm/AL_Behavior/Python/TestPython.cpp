#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Python/TestPython.h>

namespace AL_Behavior
{
    namespace Python
    {
        TestPython::TestPython()
        {

        }

        QStringList TestPython::GetArguments()
        {
            QStringList arguments;

            //py name
            arguments.append(AwmProperties::Inst()->getPyName__AMagic_core_global_test_message());

            return arguments;
        }

        void TestPython::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
        {
            Base::ProcCb_finished(exitCode, exitStatus);

            emit AwmSignal::GetInst()->signalLogApp("------------------ TestPy Finished --------------");
        }
    }
};

