#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/RealSocket.h>

#include <QTcpSocket>
#include <QAbstractSocket>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#endif

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            RealSocket::RealSocket()
                : _Socket(std::make_unique<QTcpSocket>())
            {
            }

            RealSocket::~RealSocket() = default;

            bool RealSocket::Connect(const QString& host, quint16 port, int connectTimeoutMs)
            {
                _Socket->connectToHost(host, port);
                if (!_Socket->waitForConnected(connectTimeoutMs))
                    return false;

                const qint64 fd = _Socket->socketDescriptor();
                if (fd != -1) {
                    const int size = 256 * 1024;
#ifdef _WIN32
                    ::setsockopt(static_cast<SOCKET>(fd), SOL_SOCKET, SO_RCVBUF,
                        reinterpret_cast<const char*>(&size), sizeof(size));
                    ::setsockopt(static_cast<SOCKET>(fd), SOL_SOCKET, SO_SNDBUF,
                        reinterpret_cast<const char*>(&size), sizeof(size));
#else
                    ::setsockopt(static_cast<int>(fd), SOL_SOCKET, SO_RCVBUF, &size, sizeof(size));
                    ::setsockopt(static_cast<int>(fd), SOL_SOCKET, SO_SNDBUF, &size, sizeof(size));
#endif
                }

                return true;
            }

            void RealSocket::Disconnect()
            {
                _Socket->disconnectFromHost();
            }

            bool RealSocket::WaitForDisconnected(int msecs)
            {
                return _Socket->waitForDisconnected(msecs);
            }

            bool RealSocket::IsDisconnected() const
            {
                return _Socket->state() == QAbstractSocket::UnconnectedState;
            }

            qint64 RealSocket::Write(const char* data, qint64 size)
            {
                return _Socket->write(data, size);
            }

            bool RealSocket::WaitForBytesWritten(int msecs)
            {
                return _Socket->waitForBytesWritten(msecs);
            }

            QByteArray RealSocket::Read(qint64 maxSize)
            {
                return _Socket->read(maxSize);
            }

            qint64 RealSocket::BytesAvailable() const
            {
                return _Socket->bytesAvailable();
            }

            bool RealSocket::WaitForReadyRead(int msecs)
            {
                return _Socket->waitForReadyRead(msecs);
            }

            QByteArray RealSocket::ReadAll()
            {
                return _Socket->readAll();
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
