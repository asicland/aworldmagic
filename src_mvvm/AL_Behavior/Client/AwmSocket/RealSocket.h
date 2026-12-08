#pragma once

#include <AL_Behavior/Client/AwmSocket/Base_awmsock.h>

#include <memory>

class QTcpSocket;

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            class RealSocket : public Base
            {
            private:
                std::unique_ptr<QTcpSocket> _Socket;

            public:
                RealSocket();
                ~RealSocket() override;

                bool Connect(const QString& host, quint16 port, int connectTimeoutMs) override;
                void Disconnect() override;
                bool WaitForDisconnected(int msecs) override;
                bool IsDisconnected() const override;

                qint64 Write(const char* data, qint64 size) override;
                bool WaitForBytesWritten(int msecs) override;
                QByteArray Read(qint64 maxSize) override;
                qint64 BytesAvailable() const override;
                bool WaitForReadyRead(int msecs) override;
                QByteArray ReadAll() override;
            };

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
