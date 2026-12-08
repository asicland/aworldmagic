#pragma once

#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        namespace Simulation
        {
            class BuildAndRunTestCase : public Base
            {
            private:
                QString _ProjectPath;
                VLNV _Vlnv;
                QStringList _TcNameList;

            public:
                explicit BuildAndRunTestCase(const QString& prjPath, const VLNV& vlnv, const QStringList &tcNameList);

            protected:
                virtual QStringList GetArguments() override;
                virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
                virtual void ProcCb_readyReadStandardOutput() override;
            };
        }
    }
};

