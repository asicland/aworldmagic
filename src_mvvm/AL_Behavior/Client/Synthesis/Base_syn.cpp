#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/Synthesis/Base_syn.h>
#include <AL_Behavior/Factory.h>


namespace AL_Behavior
{
    namespace Client
    {
        namespace Synthesis
        {

            //-----
            // Function: Base::Base()
            // Changed: 30.11.2026 ? Forward the loaded tool-server item to Client::Base.
            //-----
            Base::Base(const QString& srvAddr, int srvPortNum,
                EWorkType workType,
                const QString& configPathFileName,
                const QString& tclPathFileName,
                const QString& localLogPathFileName,
                const QString& remoteLogPathFileName,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer
            )
                : Client::Base(workType, srvAddr, srvPortNum, toolServer)
                , _LocalLogPathFileName(localLogPathFileName)
                , _RemoteLogPathFileName(remoteLogPathFileName)
            {
                //Setup Commaond
                QString cmdSource = QStringLiteral("source ") + configPathFileName;
                QString cmdChangeWorkDir = QStringLiteral("cd ~/work/DCSHELL/ ");

                QString cmdRun = QStringLiteral("dc_shell-xg-t -64 -f %1 > %2")
                    .arg(tclPathFileName)
                    .arg(_RemoteLogPathFileName)
                    ;

                QString fullCmd = cmdSource + QStringLiteral(";")
                    + cmdChangeWorkDir + QStringLiteral(";")
                    + cmdRun;
                _Command.reset(new Protocol::Command(this->eWorkType(), fullCmd));

                //Result Log File Downloader 
                _ResultLogFileDownloader.reset(new Protocol::FileDownloader(this->eWorkType()
                    , _RemoteLogPathFileName
                    , _LocalLogPathFileName
                ));
            }

            int Base::GetParallelWorkerCount() const
            {
                return 2;
            }

            int Base::GetParallelWorkerCountForRound(int roundIdx) const
            {
                Q_UNUSED(roundIdx);
                return GetParallelWorkerCount();
            }

            void Base::ServicePrepare()
            {
                Client::Base::ServicePrepare();

                QStringList msgList;
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);

                msgList.clear();
                msgList.append(QStringLiteral("=================================================="));
                msgList.append(QStringLiteral("Starting %1").arg(AwmConst::Inst()->ConvertEWorkTypeToString(this->eWorkType())));
                msgList.append(_Command->GetCommandString());
                msgList.append(QStringLiteral("=================================================="));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

//#ifdef _DEBUG
//                for (auto s : msgList) {
//                    ALOGD(s);
//                }
//#endif
            }

            void Base::ServiceAllThreadFinished(int repeatIdx)
            {
                QStringList msgList;
                msgList.append(QStringLiteral("======== %1 Done ========").arg(AwmConst::Inst()->ConvertEWorkTypeToString(this->eWorkType())));
                msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                    .arg(_ErrorCount));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

                msgList.clear();
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);
                //emit AwmSignal::GetInst()->signalMenuActionChecked(EMainMenu::Synthesis_Base);
            }

            bool Base::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                bool bRet;

                Q_UNUSED(repeatIdx);

                switch (threadIndex)
                {
                case 0:
                    bRet = this->ServiceCommand(wire);
                    break;

                case 1:
                    bRet = this->ServiceMonitor(wire);
                    break;

                default:
                    bRet = false;
                    Q_ASSERT(false);
                    break;
                }

                return bRet;
            }

            bool Base::ServiceCommand(QSharedPointer<Protocol::Wire> wire)
            {
                QStringList resultList = _Command->Run(wire);
                //_ResultLogFileDownloader->Run(wire);

                //emit AwmSignal::GetInst()->signalSynthesisAnalyzeDone(_LocalLogPathFileName);
                //emit AwmSignal::GetInst()->signalSimulationMakeTestBenchDone(_LocalLogPathFileName);
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, resultList);

                return true;
            }

            bool Base::ServiceMonitor(QSharedPointer<Protocol::Wire> wire)
            {
                int count = 0;
                int beforeFileSize = 0;
                int curPos = 0;

                QElapsedTimer logTimer;
                logTimer.start();

                AwmConsole::GetInst()->Show();
                
                while (!this->IsServiceFinished(/*repeatIdx*/0, /*threadIdx*/0)) {

                    int fileSize = _ResultLogFileDownloader->GetFileSize(wire);
                    if (fileSize > beforeFileSize) {

                        QByteArray byteArr;
                        int rdSize = fileSize - beforeFileSize;

                        _ResultLogFileDownloader->GetFileData(wire, curPos, rdSize, byteArr);

                        curPos += rdSize;
                        beforeFileSize = fileSize;

                        AwmConsole::GetInst()->Print(byteArr);
                    }

                    if (logTimer.elapsed() >= 10'000) { // 10ÃÊ
                        QString msg = QStringLiteral("downloaded=%1 bytes")
                            .arg(beforeFileSize);

                        emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, msg);
                        logTimer.restart();
                    }

                    QThread::msleep(10);
                }


                int fileSize = _ResultLogFileDownloader->GetFileSize(wire);
                if (fileSize > beforeFileSize) {

                    QByteArray byteArr;
                    int rdSize = fileSize - beforeFileSize;

                    _ResultLogFileDownloader->GetFileData(wire, curPos, rdSize, byteArr);

                    curPos += rdSize;
                    beforeFileSize = fileSize;

                    AwmConsole::GetInst()->Print(byteArr);
                }

                //FreeConsole();
                return true;
            }

            bool Base::Break()
            {
                if (_Command->IsValidLastPid() && !_Command->IsFinish()) {
                    // send 'pkill -P [PID]'
                    // Changed: 30.11.2026 ? Pass the tool server stored on this client.
                    auto cliCmd = AL_Behavior::Client::Factory::KillAllChildProcess(
                        this->ServerAddr(),
                        this->ServerPortNum(),
                        this->eWorkType(),
                        _Command->GetLastPid(),
                        this->LoadedToolServer());
                    cliCmd->RunAsync();
                }
                return true;
            }

        } // end of 'namespace Synthesis'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
