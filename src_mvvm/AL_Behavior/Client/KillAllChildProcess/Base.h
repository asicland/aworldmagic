#pragma once

#include <AL_Behavior/Client/Base.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace KillAllChildProcess
        {
            // Changed: 09.12.2026 — Nested kill class Remote renamed to RemoteLinuxServer.
            /*!
             * Abstract Break-kill client. Subclasses kill either a Windows host PID or a Linux PID over Wire.
             * Added: 09.12.2026
             *
             * WSL and LocalWin run taskkill on the VirSocket QProcess PID.
             * LocalLinux and RemoteLinuxServer send a Linux kill script through Wire.
             */
            class Base : public Client::Base
            {
            public:
                class WSL;
                class LocalWin;
                class LocalLinux;
                // Changed: 09.12.2026 — Renamed from Remote.
                class RemoteLinuxServer;

            protected:
                // Changed: 09.12.2026 — Parent PID comment names RemoteLinuxServer instead of Remote.
                /*!
                 * Store the parent PID and forward the loaded tool server.
                 * Added: 09.12.2026
                 *
                 * @param [in] srvAddr Tool-server address.
                 * @param [in] srvPortNum Tool-server port.
                 * @param [in] eWorkType Work type for logs from this client.
                 * @param [in] parentPID Process id to kill. Windows PID for WSL and LocalWin. Linux PID for LocalLinux and RemoteLinuxServer.
                 * @param [in] toolServer Item stored at project load. Null means Remote.
                 */
                explicit Base(
                    const QString& srvAddr,
                    int srvPortNum,
                    EWorkType eWorkType,
                    qint32 parentPID,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                /*!
                 * Windows host kill text for the VirSocket shell tree.
                 * Added: 09.12.2026
                 *
                 * @param [in] parentPID Windows PID of wsl.exe or cmd.exe.
                 * @return `taskkill /F /T /PID` command text.
                 */
                static QString HostTaskKillCommand(qint32 parentPID);

                /*!
                 * Kill the Windows host process tree and log the command.
                 * Added: 09.12.2026
                 *
                 * Does not send the kill through VirSocket.
                 *
                 * @param [in] typeLabel Log name. WSL or Local_Win.
                 * @return True after taskkill has been started and waited on.
                 */
                bool RunHostTaskKill(const QString& typeLabel);

                /*!
                 * Linux kill of parentPID and every descendant.
                 * Added: 09.12.2026
                 *
                 * pkill -P only SIGTERMs direct children, so script and simv survive.
                 *
                 * @param [in] parentPID Linux PID known to the agent.
                 * @return bash script that walks pgrep -P and then SIGKILLs parentPID.
                 */
                static QString DescendantSigKillCommand(qint32 parentPID);

                /*!
                 * Work types whose Break must force-stop dc_shell.
                 * Added: 09.12.2026
                 *
                 * make_syn registers as Synthesis_Compile.
                 *
                 * @param [in] eWorkType Work type of this Break.
                 * @return True for Synthesis_Compile and Synthesis_make_syn.
                 */
                static bool IsSynthesisForceKillWorkType(EWorkType eWorkType);

                // Changed: 09.12.2026 — LocalLinux only. RemoteLinuxServer sends its own bash script.
                // Changed: 09.12.2026 — Shared by LocalLinux and RemoteLinuxServer.
                /*!
                 * Wire kill script for LocalLinux.
                 * Added: 09.12.2026
                 *
                 * On Linux, synthesis uses RemoteProject_Default_tool, then Project_Default_tool,
                 * for bin/dc_main.tcl and pkill -9 -f. An empty path falls back to DescendantSigKillCommand.
                 * On Windows, synthesis uses RemoteProject_Default_tool only. An empty path falls back to pkill -P.
                 * Every other work type uses DescendantSigKillCommand.
                 *
                 * @param [in] eWorkType Work type of this Break.
                 * @param [in] parentPID Linux PID known to the agent.
                 * @return Command text passed to Protocol::Command.
                 */
                static QString BuildWireKillCommand(EWorkType eWorkType, qint32 parentPID);

                /*!
                 * Log the Wire kill command.
                 * Added: 09.12.2026
                 *
                 * Synthesis is a Warning. On Linux the text is "Synthesis Break kill".
                 * On Windows the text is "Synthesis Break remote kill".
                 * Every other work type is Info and uses nonSynthesisPrefix plus the command.
                 *
                 * @param [in] commandString Command sent on the Wire.
                 * @param [in] nonSynthesisPrefix Info prefix, including the trailing space. Local_Linux or Remote.
                 */
                void LogWireKill(const QString& commandString, const QString& nonSynthesisPrefix);

                int GetParallelWorkerCountForRound(int roundIdx) const override;

                bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override = 0;

            private:
                //! Process id passed to the kill command. Added: 09.12.2026
                qint32 _ParentPID;
            };
        }
    }
};
