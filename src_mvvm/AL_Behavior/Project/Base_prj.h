#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Interface/Behavior.h>

namespace AL_Behavior
{
    namespace Project
    {
        class Base : public AL_Interface::BehaviorProject
        {
            Q_OBJECT

        private:
            bool _IsFinish;
            int _ExpectedThreadCount;
            int _ThreadFinishedCount;

        private:
            int _ErrorCount;

        protected:
            explicit Base();

        public:
            bool RunSync() override;
            bool RunAsync() override;
            bool IsFinish() override final;
            bool Break() override;

        protected:
            virtual void ServicePrepare() = 0;
            virtual bool ServiceRun(int threadIndex) = 0;
            virtual void ServiceFinished() = 0;

            virtual int GetThreadCount();

        protected:
            void ErrorCountInc();

        private:
            bool Service(int threadIndex);

        private slots:
            void slotThreadFinished();
        };
    } // end of 'namespace Project'
} // end of 'namespace AL_Behavior'

