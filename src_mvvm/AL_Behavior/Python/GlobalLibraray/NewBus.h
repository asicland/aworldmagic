#pragma once

#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        namespace GlobalLibrary
        {
            class NewBus : public Base
            {
            private:
                VLNV _Vlnv;

            public:
                explicit NewBus(const VLNV& vlnv);

            protected:
                virtual QStringList GetArguments() override;
                virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
                virtual void ProcCb_readyReadStandardOutput() override;
            };
        }
    }
};

