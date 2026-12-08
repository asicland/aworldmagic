#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            FileDownloader::FileDownloader(
                EWorkType eWorkType, 
                const QString& remotePathFileName, 
                const QString& localPathFileName) :
                _eWorkType(eWorkType)
                , _RemotePathFileName(remotePathFileName)
                , _LocalPathFileName(localPathFileName)
            {


            }

            const QString& FileDownloader::LocalPathFileName()
            {
                return _LocalPathFileName;
            }

            bool FileDownloader::Run(QSharedPointer<Protocol::Wire> wire)
            {
                wire->FlushReadBuffer();

                QString dirPath = QFileInfo(_LocalPathFileName).absolutePath();
                if (!dirPath.isEmpty() && !QDir().mkpath(dirPath)) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                        QStringLiteral("Proc_FileDownload: failed to create directory [") + dirPath + QStringLiteral("]"));
                    return false;
                }

                QFile f(_LocalPathFileName);
                if (!f.open(QIODevice::WriteOnly)) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to open localfile");
                    return false;
                }

                qint64 fileSize = wire->FileDownloadReadFileSize(_RemotePathFileName);
                //ALOGD("fileSize=" << fileSize);
                //emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Info, QStringLiteral("fileSz=%1").arg(fileSize));
                if (fileSize < 0) {
                    return false;
                }

                qint64 written = 0;
                qint64 readPos = 0;

                while (written < fileSize) {

                    quint64 toRead = qMin(static_cast<quint64>(1024 * 1024 * 4), (quint64)(fileSize - written));
                    QByteArray chunk = wire->FileDownloadReadFile(_RemotePathFileName, readPos, toRead);
                    if (f.write(chunk) != chunk.size()) {
                        f.close();
                        return false;
                    }
                    written += toRead;
                    readPos += toRead;
                }

                f.close();

                return true;
            }

            bool FileDownloader::GetFileData(QSharedPointer<Protocol::Wire> wire, qint64  readStartPos, qint64 readSize, /*OUT*/QByteArray& byteArr)
            {
                wire->FlushReadBuffer();
                
                qint64 written = 0;
                qint64 readPos = readStartPos;

                while (written < readSize) {

                    quint64 toRead = qMin(static_cast<quint64>(1024 * 1024 * 4), (quint64)(readSize - written));
                    QByteArray chunk = wire->FileDownloadReadFile(_RemotePathFileName, readPos, toRead);
                    
                    byteArr += chunk;

                    written += toRead;
                    readPos += toRead;
                }

                return true;
            }

            qint64 FileDownloader::GetFileSize(QSharedPointer<Protocol::Wire> wire)
            {
                wire->FlushReadBuffer();
                qint64 fileSize = wire->FileDownloadReadFileSize(_RemotePathFileName);

                return fileSize;
            }


        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

