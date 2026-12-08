#pragma once

#include <AL_Behavior/Client/AwmSocket/Base_awmsock.h>

#include <QByteArray>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            class VirSocket : public Base
            {
            private:
                bool _Connected = false;
                QByteArray _RequestBuffer;
                QByteArray _ResponseBuffer;
                qint64 _ResponseReadPos = 0;

                //! Type from the tool server passed at construction. Added: 30.11.2026
                AL_Sim::Config::Item::ToolServer::EType _ToolServerType;

                //! Running local shell. The PID frame is already queued. OUT waits for exit. Added: 02.12.2026
                struct CmdState;
                CmdState* _CmdState = nullptr;

                void EnsureResponseReady();

                /*!
                 * Drop the shell owned by this socket.
                 * Added: 02.12.2026
                 *
                 * A shell that is still running is killed with its descendants.
                 * A shell that has already exited is deleted with no signal.
                 */
                void ReleaseCmdState();

            public:
                // Changed: 02.12.2026 — StartCmdRequest refuses Remote. The PID frame is returned before the shell exits.
                // Changed: 30.11.2026 — Keep the loaded tool-server type for CMD requests.
                /*!
                 * In-process socket for a local or WSL tool server.
                 * Added: 30.11.2026
                 *
                 * A null pointer stores Remote. StartCmdRequest then refuses to start.
                 *
                 * @param [in] toolServer Item stored at project load.
                 */
                explicit VirSocket(QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                // Changed: 02.12.2026 — Kill a shell that is still running when the socket is destroyed.
                ~VirSocket() override;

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
