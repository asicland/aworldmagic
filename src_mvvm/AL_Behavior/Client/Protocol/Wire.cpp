#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Behavior/Client/Protocol/Wire.h>
#include <AL_Signal2/AwmSignal2.h>

#define ACK_VALUE 0x12345600
//#define SRV_CHUNK_SIZE 65536
#define SRV_CHUNK_SIZE 1024

#define SEND_PID_HDR 0xAABB0000u
#define SEND_PID_TAIL 0xCCDD0000u

namespace AL_Behavior
{
    namespace Client
    {
        namespace Protocol
        {
            Wire::Wire(QSharedPointer<AwmSocket::Base> socket, EWorkType eWorkType) :
                _Socket(socket)
                ,_eWorkType(eWorkType)
            {

                
            }

            void Wire::FlushReadBuffer()
            {
                _Socket->ReadAll();
            }

            bool Wire::WriteLine(const QByteArray& line)
            {
                QByteArray buf = line + "\n";
                qint64 total = 0;
                while (total < buf.size()) {
                    qint64 w = _Socket->Write(buf.constData() + total, buf.size() - total);
                    if (w <= 0) return false;
                    total += w;
                    if (!_Socket->WaitForBytesWritten(5000)) return false;
                }
                return true;
            }

#if 0
            QByteArray Wire::ReadLine(int readByteCount, int timeOut)
            {
                if (_Socket->bytesAvailable() >= readByteCount ) {
                    if (!_Socket->waitForReadyRead(timeOut) && _Socket->bytesAvailable() == 0)
                        return QByteArray();
                }

                return _Socket->readLine();
            }
#endif 

            QByteArray Wire::ReadLine()
            {
                QByteArray result;

                while (true) {
                    if (_Socket->BytesAvailable() >= 1) {
                        QByteArray b = _Socket->Read(1);
                        if (b.isEmpty())
                            return QByteArray();
                        result.append(b[0]);
                        if (b[0] == '\n')
                            return result;
                    } 
                    else {
                        QEventLoop().processEvents();
                        QThread::msleep(100);
                    }
                }
            }

            bool Wire::WriteSize64(qint64 value)
            {
                qint64 n = _Socket->Write(reinterpret_cast<const char*>(&value), sizeof(value));
                return n == sizeof(value);
            }

            bool Wire::ReadSize32(qint32& value)
            {
                while (_Socket->BytesAvailable() < 4) {
                    QEventLoop().processEvents();
                    QThread::msleep(100);
                }

                QByteArray buf = _Socket->Read(4);
                Q_ASSERT(buf.size() == 4);
                
                quint32 out = 0;
                for (int i = 0; i < 4; ++i)
                    out |= (static_cast<quint32>(static_cast<unsigned char>(buf[i])) << (i * 8));

                value = static_cast<qint32>(out);

                return true;
            }

            bool Wire::ReadPID(qint32& value)
            {
                qint32 hdrVal = 0, pidValue = 0, tailVal = 0;
                if (!this->ReadSize32(hdrVal)) {
                    ALOGD("FAIL: this->ReadSize32(hdrVal)");
                    Q_ASSERT(false);
                    return false;
                }
                if (!this->ReadSize32(pidValue)) {
                    ALOGD("FAIL: this->ReadSize32(pidValue)");
                    Q_ASSERT(false);
                    return false;
                }
                if (!this->ReadSize32(tailVal)) {
                    ALOGD("FAIL: this->ReadSize32(tailVal)");
                    Q_ASSERT(false);
                    return false;
                }

                if (static_cast<quint32>(hdrVal) != SEND_PID_HDR || static_cast<quint32>(tailVal) != SEND_PID_TAIL) {
                    ALOGD("FAIL: if (static_cast<quint32>(hdrVal) != SEND_PID_HDR || static_cast<quint32>(tailVal) != SEND_PID_TAIL)");
                    Q_ASSERT(false);
                    return false;
                }
                value = pidValue;
                return true;
            }
                        
            QStringList Wire::ReadOUT()
            {
                QStringList resultStringList;

                //////////////////////
                //Read OUT
                QByteArray type = this->ReadLine();
                if (type.isEmpty()) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("[SendCommand] fail to read type"));
                    return resultStringList;
                }

                if (type == "OUT\n") {
                    if (_Socket->BytesAvailable() < 8 && !_Socket->WaitForReadyRead(1000)) {
                        emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("[ReadOUT] timeout readByteSize"));
                        return resultStringList;
                    }
                    QByteArray sizeBuf = _Socket->Read(8);
                    if (sizeBuf.size() != 8) return resultStringList;
                    quint64 len = 0;
                    for (int i = 0; i < 8; ++i)
                        len |= (static_cast<quint64>(static_cast<unsigned char>(sizeBuf[i])) << (i * 8));
                    QByteArray content;
                    while (content.size() < static_cast<int>(len)) {
                        if (_Socket->BytesAvailable() == 0 && !_Socket->WaitForReadyRead(1000)) {
                            emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("[ReadOUT] timeout readData"));
                            break;
                        }
                        content += _Socket->Read(static_cast<qint64>(len) - content.size());
                        //ALOGD("content=" << content);
                    }

                    QString text = QString::fromUtf8(content);

                    QStringList lines = text.split(QLatin1Char('\n'));
                    if (!lines.isEmpty() && lines.last().isEmpty())
                        lines.removeLast();

                    resultStringList = lines;
                    //ALOGD("text=" << content);
                    //emit AwmSignal::GetInst()->signalLogWorkList(_eWorkType, ELogType::Info, lines);
                }
                else if (type == "ERR\n") {
                    QByteArray msg = this->ReadLine();
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("[SendCommand] fail to respone"));
                    resultStringList.append(QString::fromUtf8(msg));
                }

                return resultStringList;
            }

            qint64 Wire::FileDownloadReadFileSize(const QString& remotePathFileName)
            {
                if (!this->WriteLine("GET")) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to write  'GET'");
                    return -1;
                }

                if (!this->WriteLine(remotePathFileName.toUtf8())) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to write  'remoteFileName' ");
                    return -1;
                }
                this->WriteSize64(0); //pos
                this->WriteSize64(0); //size

                QByteArray type = this->ReadLine();
                if (type.isEmpty()) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to read  'type'");
                    return -1;
                }
                if (type == "ERR\n") {
                    QByteArray msg = this->ReadLine();
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                        QStringLiteral("Proc_FileDownload: ") + QString::fromUtf8(msg).trimmed()
                        + QStringLiteral("[remotePathFileName=") + remotePathFileName + QStringLiteral("]")
                    );
                    return -1;
                }
                if (type != "FILE\n") {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("type is not 'FILE' (input=[%1]").arg(type));
                    return -1;
                }


                if ((_Socket->BytesAvailable() < 8) && !_Socket->WaitForReadyRead(1000)) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "wait timeout to read first 8 byte");
                    return -1;
                }
                QByteArray sizeBuf = _Socket->Read(8);
                if (sizeBuf.size() != 8) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "read fail first 8byte");
                    return -1;
                }
                quint64 size = 0;
                for (int i = 0; i < 8; ++i)
                    size |= (static_cast<quint64>(static_cast<unsigned char>(sizeBuf[i])) << (i * 8));

                return size;
            }

            QByteArray Wire::FileDownloadReadFile(const QString& remotePathFileName, qint64 readPos, qint64 readSize)
            {
                if (!this->WriteLine("GET")) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to write  'GET'");
                    return QByteArray();
                }

                if (!this->WriteLine(remotePathFileName.toUtf8())) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to write  'remoteFileName' ");
                    return QByteArray();
                }
                this->WriteSize64(readPos); //pos
                this->WriteSize64(readSize); //size

                QByteArray type = this->ReadLine();
                if (type.isEmpty()) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "fail to read  'type'");
                    return QByteArray();
                }
                if (type == "ERR\n") {
                    QByteArray msg = this->ReadLine();
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                        QStringLiteral("Proc_FileDownload: ") + QString::fromUtf8(msg).trimmed()
                        + QStringLiteral("[remotePathFileName=") + remotePathFileName + QStringLiteral("]")
                    );
                    return QByteArray();
                }
                if (type != "FILE\n") {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, QStringLiteral("type is not 'FILE' (input=[%1]").arg(type));
                    return QByteArray();
                }


                if ((_Socket->BytesAvailable() < 8) && !_Socket->WaitForReadyRead(1000)) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "wait timeout to read first 8 byte");
                    return QByteArray();
                }
                QByteArray sizeBuf = _Socket->Read(8);
                if (sizeBuf.size() != 8) {
                    emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "read fail first 8byte");
                    return QByteArray();
                }
                volatile quint64 fileSize = 0;
                for (int i = 0; i < 8; ++i)
                    fileSize |= (static_cast<quint64>(static_cast<unsigned char>(sizeBuf[i])) << (i * 8));

                QByteArray chunk;
                chunk.reserve(readSize);  // reserve ByteArray to improve performance

                qint64 written = 0;
                while (written < readSize) {
                    quint64 toRead = qMin((quint64)SRV_CHUNK_SIZE, (quint64)(readSize - written));

                    if (_Socket->BytesAvailable() == 0 && !_Socket->WaitForReadyRead(1000)) {
                        emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error, "wait timeout to read data");
                        return QByteArray();
                    }
                    QByteArray part = _Socket->Read(toRead);

                    chunk += part;
                    written += part.size();
                }

                Q_ASSERT(chunk.size() == readSize);

                return chunk;
            }

            bool Wire::FileUpload(const QString& localPathFileName, const QString& remotePathFileName)
            {
                //constexpr int kChunkSize = 65536;
                constexpr int kChunkSize = 1024;

                QFile f(localPathFileName);
                if (!f.open(QIODevice::ReadOnly))
                    return false;
                if (f.size() < 0) {
                    f.close();
                    return false;
                }
                quint64 size = static_cast<quint64>(f.size());
                
                if (!this->WriteLine("PUT") || !this->WriteLine(remotePathFileName.toUtf8()))
                    return false;

                unsigned char sizeBuf[8];
                for (int i = 0; i < 8; ++i)
                    sizeBuf[i] = static_cast<unsigned char>(size >> (i * 8));
                qint64 total = 0;
                while (total < 8) {
                    qint64 w = _Socket->Write(reinterpret_cast<const char*>(sizeBuf) + total, 8 - total);
                    if (w <= 0) {
                        f.close();
                        return false;
                    }
                    total += w;
                    if (!_Socket->WaitForBytesWritten(5000)) {
                        f.close();
                        return false;
                    }
                }

                QByteArray chunk;
                chunk.resize(kChunkSize);
                quint64 remain = size;
                while (remain > 0) {
                    qint64 toRead = static_cast<qint64>(qMin(static_cast<quint64>(kChunkSize), remain));
                    qint64 n = f.read(chunk.data(), toRead);
                    if (n != toRead) {
                        f.close();
                        return false;
                    }
                    qint64 written = 0;
                    while (written < n) {
                        qint64 w = _Socket->Write(chunk.constData() + written, n - written);
                        if (w <= 0) {
                            f.close();
                            return false;
                        }
                        written += w;
                        if (!_Socket->WaitForBytesWritten(5000)) {
                            f.close();
                            return false;
                        }
                    }
                    remain -= static_cast<quint64>(toRead);
                }

                f.close();

                
                QByteArray type = this->ReadLine();
                if (type.isEmpty())
                    return false;

                if (type.trimmed() == "OK")
                    return true;

                QByteArray msg = this->ReadLine();
                emit AwmSignal::GetInst()->signalLogWork(_eWorkType, ELogType::Error,
                    QStringLiteral("Proc_FileUpload: ") + QString::fromUtf8(msg).trimmed());
                return false;
            }

        };  // end of 'namespace Protocol'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'

