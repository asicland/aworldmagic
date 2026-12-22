#pragma once

#include <AL_Behavior/Client/KillAllChildProcess/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            /*!
             * Break kill for tool_server.type WSL.
             * Added: 09.12.2026
             *
             * The VirSocket parent is wsl.exe. taskkill runs on that Windows PID.
             */
            class Base::WSL : public Base
            {
            public:
                /*!
                 * Store the Windows PID of wsl.exe.
                 * Added: 09.12.2026
                 *
                 * @param [in] srvAddr Tool-server address.
                 * @param [in] srvPortNum Tool-server port.
                 * @param [in] eWorkType Work type for logs from this client.
                 * @param [in] parentPID Windows PID of wsl.exe.
                 * @param [in] toolServer Item stored at project load.
                 */
                explicit WSL(
                    const QString& srvAddr,
                    int srvPortNum,
                    EWorkType eWorkType,
                    qint32 parentPID,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

            protected:
                bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
            };
        }
    }
};
