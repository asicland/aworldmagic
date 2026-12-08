#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Behavior/Python/Base_py.h>

namespace AL_Behavior
{
    namespace Python
    {
        
        Base::Base()
            : _QProcess(new QProcess())
            , _PyExeName(AwmProperties::Inst()->getPy3Exe())
            , _IsFinish(false)
        {
            
        }

        QProcess* Base::GetProcess()
        {
            return _QProcess.get();
        }

        bool Base::IsFinish()
        {
            return _IsFinish;
        }
  
        void Base::Run()
        {
            // Set environment variable AWM_DEBUG=1
            QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
#ifdef _DEBUG
            env.insert(AwmConst::Inst()->getAwmDebugName(), "1");
#else
            env.insert(AwmConst::Inst()->getAwmDebugName(), "0");
#endif
            _QProcess->setProcessEnvironment(env);
            _QProcess->setProcessChannelMode(QProcess::MergedChannels);


            QObject::connect(_QProcess.get(), &QProcess::readyReadStandardOutput, [=]() {
                ProcCbStub_readyReadStandardOutput(this);
                });

            QObject::connect(_QProcess.get(), &QProcess::readyReadStandardError, [=]() {
                ProcCbStub_readyReadStandardError(this);
                });

            QObject::connect(_QProcess.get(), &QProcess::started, [=]() {
                ProcCbStub_started(this);
                });

            QObject::connect(_QProcess.get(), &QProcess::finished, [=](int exitCode, QProcess::ExitStatus exitStatus) {
                ProcCbStub_finished(this, exitCode, exitStatus);
                });

            QObject::connect(_QProcess.get(), &QProcess::errorOccurred, [=]() {
                ProcCbStub_errorOccurred(this);
                });

            QObject::connect(_QProcess.get(), &QProcess::stateChanged, [=](QProcess::ProcessState state) {
                ProcCbStub_stateChanged(this, state);
                });

            QStringList arguments = this->GetArguments();
            QString argumentsString = arguments.join(" ");  // Join with space
            QStringList pyMsgList;
            pyMsgList.append("----------------------------------------------");
            pyMsgList.append(_PyExeName);
            pyMsgList.append(argumentsString);
            pyMsgList.append("----------------------------------------------");
            emit AwmSignal::GetInst()->signalLogPythonStringList(pyMsgList);

            _QProcess->start(_PyExeName, arguments);
        }

        void Base::ProcCbStub_readyReadStandardOutput(Base* pObj)
        {
#if 1
            pObj->ProcCb_readyReadStandardOutput();

#else
#if 1
            //ALOGD("+++++++++++++++++++++++++++++++");
            QStringList strList;
            while (pObj->_QProcess->canReadLine())
            {
                QString output = pObj->_QProcess->readLine();
                //ALOGD("output=[" << output << "]");
                //if (output.contains("[ SYSTEM ]")) {
                strList.append(output);
                //}
               emit AwmSignal::GetInst()->signalLogPython(output);
            }
            //emit AwmSignal::GetInst()->signalLogPythonStringList(strList);
            //ALOGD("-------------------------------");
#else

            ALOGD("+++++++++++++++++++++++++++++++");
            while (pObj->_QProcess->canReadLine())
            {
                QString output = pObj->_QProcess->readLine();
                ALOGD("output=[" << output << "]");
                emit AwmSignal::GetInst()->signalLogApp(output);
            }
            ALOGD("-------------------------------");

#endif
#endif
        }

        void Base::ProcCbStub_readyReadStandardError(Base* pObj)
        {
            ALOGD("");
        }

        void Base::ProcCbStub_started(Base* pObj)
        {
            ALOGD("");
        }

        void Base::ProcCbStub_finished(Base* pObj, int exitCode, QProcess::ExitStatus exitStatus)
        {
            pObj->ProcCb_finished(exitCode, exitStatus);
        }

        void Base::ProcCbStub_errorOccurred(Base* pObj)
        {
            ALOGD("");
        }

        void Base::ProcCbStub_stateChanged(Base* pObj, QProcess::ProcessState status)
        {
            QString s;
            switch (status)
            {
            case QProcess::NotRunning:  s = "NotRunning"; break;
            case QProcess::Starting:  s = "Starting"; break;
            case QProcess::Running:  s = "Running"; break;
            default: s = "???"; break;
            }

            ALOGD("status=" << s);
        }

        void Base::ProcCb_readyReadStandardOutput()
        {

        }

        void Base::ProcCb_readyReadStandardError()
        {

        }

        void Base::ProcCb_started()
        {

        }

        void Base::ProcCb_finished(int exitCode, QProcess::ExitStatus exitStatus)
        {
            ALOGD("+++++++++++++++++++++++++++++++");
            ALOGD("exitCode=" << exitCode);
            ALOGD("exitStatus=" << ((exitStatus == QProcess::NormalExit) ? "NormalExit" : "CrashExit"));
            ALOGD("-------------------------------");

            _IsFinish = true;
        }

        void Base::ProcCb_errorOccurred()
        {

        }

        void Base::ProcCb_stateChanged(QProcess::ProcessState status)
        {

        }

    }
};

