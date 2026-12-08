#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/FileDownload.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        //-----
        // Function: FileDownload::FileDownload()
        // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
        //-----
        FileDownload::FileDownload(
            EWorkType eWorkType,
            const QString& srvAddr,
            int srvPortNum,
            const QString& remotePathFileName,
            const QString& localPathFileName,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            : Base(eWorkType, srvAddr, srvPortNum, toolServer)
            , _RemotePathFileName(remotePathFileName)
            , _LocalPathFileName(localPathFileName)
        {
        }

        int FileDownload::GetParallelWorkerCountForRound(int roundIdx) const
        {
            Q_UNUSED(roundIdx);
            return GetParallelWorkerCount();
        }

        bool FileDownload::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            QStringList resultDnList;

            QScopedPointer<Protocol::FileDownloader> fileDonwloader(new Protocol::FileDownloader(this->eWorkType(), _RemotePathFileName, _LocalPathFileName));
            bool bDownload = fileDonwloader->Run(wire);
            
            resultDnList.append("----------------- File Download -------------------");
            resultDnList.append("Remote : " + _RemotePathFileName);
            resultDnList.append("Local : " + _LocalPathFileName);
            resultDnList.append(QString("Download Result : %1").arg(bDownload));
            emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, resultDnList);

            return bDownload;
        }
    }
}
