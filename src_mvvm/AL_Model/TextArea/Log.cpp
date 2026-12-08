#include <AL_Model/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Model/TextArea/Log.h>

namespace AL_Model
{
    namespace TextArea
    {
        Log::Log() :
            _LogData(QSharedPointer<AL_Model::TextArea::LogData>(new LogData()))
        {
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogApp, this, &Log::slotApp);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogAppStringList, this, &Log::slotAppStringList);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogPythonStringList, this, &Log::slotPythonStringList);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogPython, this, &Log::slotPython);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulator, this, &Log::slotSimulator);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulatorCompile, this, &Log::slotSimulatorCompile);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulatorRun, this, &Log::slotSimulatorRun);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulatorMakeTestBench, this, &Log::slotSimulatorMakeTestBench);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulatorSyncRemoteProject, this, &Log::slotSimulatorSyncRemoteProject);
            connect(AwmSignal::GetInst(), &AwmSignal::signalLogSimulatorBuildAndRunTestCase, this, &Log::slotLogSimulatorBuildAndRunTestCase);

            
            connect(AwmSignal::GetInst(), QOverload<EWorkType, ELogType, const QString&>::of(&AwmSignal::signalLogWork), this, QOverload<EWorkType, ELogType, const QString&>::of(&Log::slotLogWork));
            connect(AwmSignal::GetInst(), QOverload<const QList<AwmLog>&>::of(&AwmSignal::signalLogWork), this, QOverload<const QList<AwmLog>&>::of(&Log::slotLogWork));

            connect(AwmSignal::GetInst(), &AwmSignal::signalLogWorkList, this, &Log::slotLogWorkList);

            //connect(AwmSignal::GetInst(), &AwmSignal::signalLogGlobalLibraryNewBus, this, &Log::slotLogGlobalLibraryNewBus);

            connect(AwmSignal::GetInst(), SIGNAL(signalLogNotice(const QString&)), this, SLOT(slotNotice(const QString&)));
            connect(AwmSignal::GetInst(), SIGNAL(signalLogError(const QString&)), this, SLOT(slotError(const QString&)));
            connect(AwmSignal::GetInst(), SIGNAL(signalLogUndefined(const QString&)), this, SLOT(slotUndefined(const QString&)));
        }

        QSharedPointer<QAbstractItemModel> Log::GetData()
        {
            return _LogData;
        }

#if 0
        void Log::Input(QString const& message) 
        {
            _LogData->Message(message);
        }

        void Log::Notice(QString const& message)
        {
            _LogData->Notice(message);
        }

        void Log::Error(QString const& message)
        {
            _LogData->Error(message);
        }

        void Log::Undefined(QString const& message)
        {
            _LogData->Undefined(message);
        }
#endif

        void Log::slotApp(const QString& message)
        {
            _LogData->AppMsg(message);
        }

        void Log::slotAppStringList(const QStringList& msgList)
        {
            _LogData->AppMsg(msgList);
        }

        void Log::slotPythonStringList(const QStringList& msgList)
        {
            _LogData->Python(msgList);
        }

        void Log::slotNotice(const QString& message)
        {
            _LogData->Notice(message);
        }

        void Log::slotError(const QString& message)
        {
            _LogData->Error(message);
        }

        void Log::slotUndefined(const QString& message)
        {
            _LogData->Undefined(message);
        }
        
        void Log::slotPython(const QString& message)
        {
            _LogData->Python(message);
        }

        void Log::slotSimulator(const QString& message)
        {
            _LogData->Simulator(message);
        }

        void Log::slotSimulatorCompile(const QString& message)
        {
            _LogData->SimulatorCompile(message);
        }

        void Log::slotSimulatorRun(const QString& message)
        {
            _LogData->SimulatorRun(message);
        }

        void Log::slotSimulatorMakeTestBench(const QString& message)
        {
            _LogData->SimulatorMakeTestBench(message);
        }

        void Log::slotSimulatorSyncRemoteProject(const QString& message)
        {
            _LogData->SimulatorSyncRemoteProject(message);
        }

        void Log::slotLogSimulatorBuildAndRunTestCase(const QString& message)
        {
            _LogData->SimulatorBuildAndRunTestCase(message);
        }

        void Log::slotLogGlobalLibraryNewBus(const QString& message)
        {
            _LogData->GlobalLibraryNewBus(message);
        }

        void Log::slotLogWork(EWorkType workType, ELogType logType, const QString& msg)
        {
            _LogData->LogWork(workType, logType, msg);
        }
         
        void Log::slotLogWork(const QList<AwmLog>& logList)
        {
            _LogData->LogWork(logList);
        }

        void Log::slotLogWorkList(EWorkType workType, ELogType logType, const QStringList& msgs)
        {
            _LogData->LogWorkList(workType, logType, msgs);
        }
    }
    
} // end of 'namespace AL_Model'

