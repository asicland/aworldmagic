#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/VirHandlers.h>

#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            namespace
            {
                bool EnsureParentDir(const QString& filePath)
                {
                    const QFileInfo info(filePath);
                    const QString dirPath = info.absolutePath();
                    if (dirPath.isEmpty())
                        return true;
                    return QDir().mkpath(dirPath);
                }
            }

            QByteArray ProcessGetRequest(VirProtocol::RequestReader& reader)
            {
                QByteArray response;
                QByteArray pathLine;
                quint64 readPos = 0;
                quint64 readSize = 0;

                if (!reader.ReadLine(pathLine)
                    || !reader.ReadSize64(readPos)
                    || !reader.ReadSize64(readSize)) {
                    VirProtocol::AppendErr(response, "read get failed");
                    return response;
                }

                const QString filePath = QString::fromUtf8(pathLine);
                QFile file(filePath);
                if (!file.open(QIODevice::ReadOnly)) {
                    VirProtocol::AppendErr(response, "open read failed");
                    return response;
                }

                const qint64 fileSize = file.size();
                if (fileSize < 0) {
                    VirProtocol::AppendErr(response, "ftell failed");
                    return response;
                }

                if (!file.seek(static_cast<qint64>(readPos))) {
                    VirProtocol::AppendErr(response, "seek failed");
                    return response;
                }

                VirProtocol::AppendFileHeader(response, static_cast<quint64>(fileSize));

                quint64 remain = readSize;
                while (remain > 0) {
                    const qint64 chunk = static_cast<qint64>(
                        qMin(remain, static_cast<quint64>(VirProtocol::BufSize)));
                    const QByteArray part = file.read(chunk);
                    if (part.size() != chunk)
                        break;
                    response.append(part);
                    remain -= static_cast<quint64>(part.size());
                }

                return response;
            }

            QByteArray ProcessPutRequest(VirProtocol::RequestReader& reader)
            {
                QByteArray response;
                QByteArray pathLine;
                quint64 fileSize = 0;

                if (!reader.ReadLine(pathLine) || !reader.ReadSize64(fileSize)) {
                    VirProtocol::AppendErr(response, "read put failed");
                    return response;
                }

                if (fileSize > VirProtocol::MaxUploadBytes) {
                    VirProtocol::AppendErr(response, "file too large");
                    return response;
                }

                QByteArray payload;
                if (!reader.ReadExact(payload, static_cast<qint64>(fileSize))) {
                    VirProtocol::AppendErr(response, "read or write failed");
                    return response;
                }

                const QString filePath = QString::fromUtf8(pathLine);
                if (!EnsureParentDir(filePath)) {
                    VirProtocol::AppendErr(response, "mkdir failed");
                    return response;
                }

                QFile file(filePath);
                if (!file.open(QIODevice::WriteOnly)) {
                    VirProtocol::AppendErr(response, "open write failed");
                    return response;
                }

                if (file.write(payload) != payload.size()) {
                    VirProtocol::AppendErr(response, "read or write failed");
                    return response;
                }

                file.close();
                VirProtocol::AppendOk(response);
                return response;
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
