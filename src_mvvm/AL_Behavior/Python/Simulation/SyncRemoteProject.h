#pragma once

#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        namespace Simulation
        {
            class SyncRemoteProject : public Base
            {
            private:
                QString _ProjectPath;
                VLNV _Vlnv;

            public:
                explicit SyncRemoteProject(const QString& prjPath, const VLNV& vlnv);

            protected:
                virtual QStringList GetArguments() override;
                virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
                virtual void ProcCb_readyReadStandardOutput() override;
            };
        }
    }
};

