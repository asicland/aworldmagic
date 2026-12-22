#pragma once

#include <AL_Behavior/Client/KillAllChildProcess/Base.h>
#include <AL_Behavior/Client/Protocol/Command.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            // Changed: 09.12.2026 — Always sends the bash descendant SIGKILL, including synthesis.
            // Changed: 09.12.2026 — Renamed from Base::Remote.
            /*!
             * Break kill for tool_server.type Remote.
             * Added: 09.12.2026
             *
             * A null tool server uses this class. Sends the Linux kill script through Wire.
             * The non-synthesis log prefix is Remote.
             */
            class Base::RemoteLinuxServer : public Base
            {
            public:
                // Changed: 09.12.2026 — Wire command is always the bash descendant SIGKILL, including synthesis.
                // Changed: 09.12.2026 — Constructor renamed with the class, from Remote to RemoteLinuxServer.
                /*!
                 * Build the Wire kill command for this parent PID.
                 * Added: 09.12.2026
                 *
                 * @param [in] srvAddr Tool-server address.
                 * @param [in] srvPortNum Tool-server port.
                 * @param [in] eWorkType Work type for logs from this client.
                 * @param [in] parentPID Linux PID known to the agent.
                 * @param [in] toolServer Item stored at project load. Null means Remote.
                 */
                explicit RemoteLinuxServer(
                    const QString& srvAddr,
                    int srvPortNum,
                    EWorkType eWorkType,
                    qint32 parentPID,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

            protected:
                bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;

            private:
                //! Wire kill script for this parent PID. Added: 09.12.2026
                QScopedPointer<Protocol::Command> _Command;
            };
        }
    }
};
