#pragma once

#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        class CreateProject : public Base
        {
        private:
            QString _ProjectName;
            QString _VendorName;
            QString _VerString;
            ECpuType _CpuType;

        public:
            explicit CreateProject(const QString& prjName, const QString& vendorName, const QString verString, ECpuType cpuType);

        protected:
            virtual QStringList GetArguments() override;
            virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
        };
    }
};

