#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/SendCommand.h>
#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>

#define SOC_BUILD3_ADDR "10.10.10.224"
#define SOC_BUILD3_PORT 29829

namespace AL_Behavior
{
    namespace Client
    {
        //-----
        // Function: SendCommand::SendCommand()
        // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
        //-----
        SendCommand::SendCommand(
            const QString& srvAddr,
            int srvPortNum,
            EWorkType workType,
            const QString& cmd,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            : Base(workType, srvAddr, srvPortNum, toolServer)
            , _CmdString(cmd)
            , _WorkType(workType)
        {

        }

        int SendCommand::GetParallelWorkerCountForRound(int roundIdx) const
        {
            Q_UNUSED(roundIdx);
            return GetParallelWorkerCount();
        }

        bool SendCommand::ResulutStringList(QStringList& resultList)
        {
            resultList.clear();
            resultList.append(_ResultList);
            return true;
        }

        bool SendCommand::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            QString cmd = _CmdString; // "ls /home -l";

            QScopedPointer<Protocol::Command> command(new Protocol::Command(this->eWorkType(), cmd));
            _ResultList = command->Run(wire);
            emit AwmSignal::GetInst()->signalLogWorkList(_WorkType, ELogType::Info, _ResultList);


            //..QString remotePathFileName;
            //QString localPathFileName;

#if 0

            remotePathFileName = "/home/awmroot/work/meson-1.3.2.tar.gz";
            localPathFileName = "c:/work/meson-1.3.2-AAAA.tar.gz";

            QStringList resultDnList;
            bool bDownload = this->Proc_FileDownload(socket, remotePathFileName, localPathFileName);
            resultDnList.append("----------------- File Download -------------------");
            resultDnList.append("Remote : " + remotePathFileName);
            resultDnList.append("local : " + localPathFileName);
            resultDnList.append("Donwload Result : " + bDownload);
            emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, resultDnList);
#endif

#if 0
            remotePathFileName = "/home/awmroot/work/meson-1.3.2-FromLocal.tar.gz";
            localPathFileName = "c:/work/meson-1.3.2-AAAA.tar.gz";

            QStringList resultUploadList;
            QScopedPointer<Protocol::FileUploader> fileUploader(new Protocol::FileUploader(this->eWorkType(), localPathFileName, remotePathFileName));
            bool bUpload = fileUploader->Run(wire);
            resultUploadList.append("----------------- File Upload -------------------");
            resultUploadList.append("Remote : " + remotePathFileName);
            resultUploadList.append("local : " + localPathFileName);
            resultUploadList.append(QString("Upload Result : %1").arg(bUpload));
            emit AwmSignal::GetInst()->signalLogWorkList(EWorkType::Design_ProjectLibaray, ELogType::Info, resultUploadList);
#endif
            return true;
        }
        
    } // end of 'namespace Client'

} // end of 'namespace AL_Behavior'





