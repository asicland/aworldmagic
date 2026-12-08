#pragma once

#include <AL_Sim/Header.h>

#include <QByteArray>
#include <QSharedPointer>
#include <QString>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            class Base
            {
            public:
                virtual ~Base() = default;

                // Changed: 30.11.2026 — Take the tool server stored at project load.
                // remote true still creates RealSocket and ignores the pointer.
                // remote false creates VirSocket with that pointer.
                // Changed: 23.11.2026 — remote true creates RealSocket on Windows and Linux.
                // remote false creates VirSocket. The default is ToolServer::DefaultRemote: true.
                // Changed: 23.11.2026 — The default argument stays RemoteServer::DefaultDisabled:
                // false on Windows and true on Linux. Linux is always disabled. Windows
                // uses disabled-win when a config is loaded.
                // Changed: 23.11.2026 — remoteServerDisabled true creates VirSocket on
                // Windows and on Linux. The default is RemoteServer::DefaultDisabled:
                // false on Windows and true on Linux.
                static QSharedPointer<Base> CreateConnected(
                    const QString& host,
                    quint16 port,
                    int connectTimeoutMs,
                    bool remote,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                virtual bool Connect(const QString& host, quint16 port, int connectTimeoutMs) = 0;
                virtual void Disconnect() = 0;
                virtual bool WaitForDisconnected(int msecs) = 0;
                virtual bool IsDisconnected() const = 0;

                virtual qint64 Write(const char* data, qint64 size) = 0;
                virtual bool WaitForBytesWritten(int msecs) = 0;
                virtual QByteArray Read(qint64 maxSize) = 0;
                virtual qint64 BytesAvailable() const = 0;
                virtual bool WaitForReadyRead(int msecs) = 0;
                virtual QByteArray ReadAll() = 0;
            };

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
