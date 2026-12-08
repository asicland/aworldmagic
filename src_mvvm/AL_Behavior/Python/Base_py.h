#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace Python
    {
        class Base : public AL_Interface::BehaviorPython
        {
        private:
            QScopedPointer<QProcess> _QProcess;
            QString _PyExeName;
            bool _IsFinish;

        protected:
            explicit Base();

        public:
            virtual void Run() override;
            virtual bool IsFinish() override;

        private:
            static void ProcCbStub_readyReadStandardOutput(Base* pyProcess);
            static void ProcCbStub_readyReadStandardError(Base* pyProcess);
            static void ProcCbStub_started(Base* pyProcess);
            static void ProcCbStub_finished(Base* pyProcess, int exitCode, QProcess::ExitStatus exitStatus);
            static void ProcCbStub_errorOccurred(Base* pyProcess);
            static void ProcCbStub_stateChanged(Base* pyProcess, QProcess::ProcessState status);

        protected:
            QProcess* GetProcess();

            virtual QStringList GetArguments() = 0;
            virtual void ProcCb_readyReadStandardOutput();
            virtual void ProcCb_readyReadStandardError();
            virtual void ProcCb_started();
            virtual void ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus);
            virtual void ProcCb_errorOccurred();
            virtual void ProcCb_stateChanged(QProcess::ProcessState status);

        };
    }
};

