#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/Base_awmsock.h>
#include <AL_Behavior/Client/AwmSocket/RealSocket.h>
#include <AL_Behavior/Client/AwmSocket/VirSocket.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            //-----
            // Function: Base::CreateConnected()
            // Changed: 30.11.2026 — Pass the loaded tool server into VirSocket.
            // RealSocket does not use it. remote true still creates RealSocket.
            // Changed: 23.11.2026 — remote true creates RealSocket on Windows and Linux.
            // remote false creates VirSocket on Windows and Linux.
            // Changed: 23.11.2026 — remoteServerDisabled true creates VirSocket on
            // Windows and on Linux. False keeps RealSocket on Windows and VirSocket on Linux.
            //-----
            QSharedPointer<Base> Base::CreateConnected(
                const QString& host,
                quint16 port,
                int connectTimeoutMs,
                bool remote,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            {
                // Changed: 30.11.2026 — VirSocket stores the loaded type for ProcessCmdRequest.
                // Changed: 23.11.2026 — A remote tool server uses RealSocket on every OS.
                // A local tool server uses VirSocket on every OS.
                // Changed: 23.11.2026 — A disabled remote server uses VirSocket on every OS.
                // False keeps the previous platform socket.
                QSharedPointer<Base> socket;
                if (remote)
                {
                    socket = QSharedPointer<RealSocket>::create();
                }
                else
                {
                    socket = QSharedPointer<VirSocket>::create(toolServer);
                }
                if (!socket->Connect(host, port, connectTimeoutMs))
                    return {};

                return socket;
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
