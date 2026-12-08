#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Project/Base_prj.h>

namespace AL_Behavior
{
    namespace Project
    {
        Base::Base() :
            _IsFinish(false)
            , _ExpectedThreadCount(0)
            , _ThreadFinishedCount(0)
            , _ErrorCount(0)
        {
            
        }

        int Base::GetThreadCount()
        {
            return 1;
        }
        
        bool Base::RunSync()
        {
            return false;
        }
        
        bool Base::RunAsync()
        {
            this->ServicePrepare();

            _IsFinish = false;
            _ExpectedThreadCount = GetThreadCount();
            _ThreadFinishedCount = 0;

            for (int i = 0; i < _ExpectedThreadCount; ++i)
            {
                QThread* thread = new QThread();
                QObject* context = new QObject();
                context->moveToThread(thread);
                connect(thread, &QThread::started, context, [this, thread, i]() {
                    Service(i);
                    thread->quit();
                });
                connect(thread, &QThread::finished, context, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);
                connect(thread, &QThread::finished, this, &Base::slotThreadFinished);
                thread->start();
            }
            return true;
        }

        bool Base::Break()
        {
            return false;
        }

        bool Base::Service(int threadIndex)
        {
            return this->ServiceRun(threadIndex);
        }
       
        bool Base::IsFinish()
        {
            return _IsFinish;
        }
        
        void Base::slotThreadFinished()
        {
            _ThreadFinishedCount++;
            if (_ThreadFinishedCount >= _ExpectedThreadCount) {
                _IsFinish = true;
                this->ServiceFinished();
            }
        }
        
        void Base::ErrorCountInc()
        {
            _ErrorCount++;
        }

    } // end of 'namespace Project'

} // end of 'namespace AL_Behavior'

