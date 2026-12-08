#pragma once

#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        class TestPython : public Base
        {
        private:

        public:
            explicit TestPython();

        protected:
            virtual QStringList GetArguments() override;
            virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
        };
    }
};

