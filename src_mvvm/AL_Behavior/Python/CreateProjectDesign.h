#pragma once

#include <AL_Behavior/Python/Base_py.h>


namespace AL_Behavior
{
    namespace Python
    {
        class CreateProjectDesign : public Base
        {
        private:
            VLNV _Vlnv;

        public:
            explicit CreateProjectDesign(const VLNV& vlnv);

        protected:
            virtual QStringList GetArguments() override;
            virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus) override;
        };
    }
};

