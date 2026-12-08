#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/FileUpload.h>
#include <AL_Behavior/Client/Protocol/FileUploader.h>
#include <AL_Behavior/Client/Protocol/Command.h>

namespace AL_Behavior
{
    namespace Client
    {
        //static QByteArray fileSha256(const QString& path) {
        //    QFile f(path);
        //    if (!f.open(QIODevice::ReadOnly))
        //        return QByteArray();
        //    QCryptographicHash hash(QCryptographicHash::Sha256);
        //    const qint64 bufSize = 64 * 1024;  // 64KB
        //    char buf[bufSize];
        //    qint64 n;
        //    while ((n = f.read(buf, bufSize)) > 0)
        //        hash.addData(QByteArrayView(buf, static_cast<qsizetype>(n)));
        //    return hash.result().toHex();
        //}

        //-----
        // Function: FileUpload::FileUpload()
        // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
        //-----
        FileUpload::FileUpload(EWorkType eWorkType, 
            const QString& srvAddr, int srvPortNum, 
            const QString& localPathFileName, const QString& remotePathFileName, 
            bool isPrintLog,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            : Base(eWorkType, srvAddr, srvPortNum, toolServer)
            , _LocalPathFileName(localPathFileName)
            , _RemotePathFileName(remotePathFileName)
            , _IsPrintLog(isPrintLog)
        {
        }

        int FileUpload::GetParallelWorkerCountForRound(int roundIdx) const
        {
            Q_UNUSED(roundIdx);
            return GetParallelWorkerCount();
        }

        bool FileUpload::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            QScopedPointer<Protocol::FileUploader> fileUploader(new Protocol::FileUploader(this->eWorkType(), _LocalPathFileName, _RemotePathFileName));
            
            //QByteArray ba = fileSha256(_LocalPathFileName);
            //QString localHash = ba;
            //ALOGD(ba);
            
            //QScopedPointer<Protocol::Command> command(new Protocol::Command(this->eWorkType(), QStringLiteral("sha256sum %1").arg(_RemotePathFileName)));
            //QStringList resultList = command->Run(wire);
            //for (auto s : resultList) {
              //  ALOGD(s);
            //}
            //QString remoteHash = resultList[0];
            //bool bUpload;

            //if (!remoteHash.startsWith(localHash)) {
                bool bUpload = fileUploader->Run(wire);

                if (_IsPrintLog) {

                    QStringList resultUploadList;
                    resultUploadList.append("----------------- File Upload -------------------");
                    resultUploadList.append("Remote : " + _RemotePathFileName);
                    resultUploadList.append("Local : " + _LocalPathFileName);
                    resultUploadList.append(QString("Upload Result : %1").arg(bUpload));
                    emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, resultUploadList);
                }
            //}
            //else {
                //bUpload = true;
                //emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, QStringLiteral("Already Upload %1").arg(_LocalPathFileName));
            //}

            

            //ALOGD("----------------- File Upload -------------------");
            //ALOGD("Remote : " + _RemotePathFileName);
            //ALOGD("Local : " + _LocalPathFileName);
            //ALOGD(QString("Upload Result : %1").arg(bUpload));

            return bUpload;
        }
    }
}
