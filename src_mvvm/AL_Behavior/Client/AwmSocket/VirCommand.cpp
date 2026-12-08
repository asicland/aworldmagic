#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/VirHandlers.h>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            //-----
            // Function: StartCmdRequest()
            // Changed: 02.12.2026 — Return the PID frame after waitForStarted and hand the
            // QProcess to the caller. OUT is appended later by AppendCmdOutput so Break All
            // can read LastPid and kill the shell while it is still running.
            // Changed: 30.11.2026 — Use the type stored on VirSocket. Do not load
            // awm.sim_cfg.json from this request.
            //-----
            QProcess* StartCmdRequest(
                VirProtocol::RequestReader& reader,
                AL_Sim::Config::Item::ToolServer::EType toolType,
                QByteArray& response)
            {
                response.clear();
                QByteArray pathLine;
                QByteArray nLine;

                if (!reader.ReadLine(pathLine) || !reader.ReadLine(nLine)) {
                    VirProtocol::AppendErr(response, "read command failed");
                    return nullptr;
                }

                bool ok = false;
                const int argCount = nLine.toInt(&ok);
                if (!ok || argCount < 0) {
                    VirProtocol::AppendErr(response, "invalid arg count");
                    return nullptr;
                }

                QByteArray commandLine = pathLine;
                for (int i = 0; i < argCount; ++i) {
                    QByteArray arg;
                    if (!reader.ReadLine(arg)) {
                        VirProtocol::AppendErr(response, "read arg failed");
                        return nullptr;
                    }
                    commandLine += ' ';
                    commandLine += arg;
                }

                // Running shell owned by the caller. Added: 02.12.2026
                QProcess* process = new QProcess();
                process->setProcessChannelMode(QProcess::MergedChannels);
                // Changed: 30.11.2026 — toolType is the argument from VirSocket.
                // Changed: 27.11.2026 — Choose the shell from tool_server.type.
                // Local_Linux uses /bin/sh. Local_Win uses cmd.exe. WSL uses wsl.exe.
                // Remote is not a virtual-socket path and fails to start.
                // Changed: 24.11.2026 — On Windows, call vcvars64.bat first so PATH/INCLUDE/LIB
                // match x64 Native Tools for VS2022 Professional, then run the command.
                // Changed: 24.11.2026 — Run the command with /bin/sh -c on Linux and cmd.exe /d /s /c on Windows.
                if (toolType == AL_Sim::Config::Item::ToolServer::EType::Remote)
                {
                    delete process;
                    VirProtocol::AppendErr(response, "start failed");
                    return nullptr;
                }

                if (toolType == AL_Sim::Config::Item::ToolServer::EType::Local_Linux)
                {
                    process->start(QStringLiteral("/bin/sh"),
                        { QStringLiteral("-c"), QString::fromUtf8(commandLine) });
                }
                else if (toolType == AL_Sim::Config::Item::ToolServer::EType::Local_Win)
                {
#if (AWM_OS == AWM_OS_WIN)
                    // Changed: 26.11.2026 — Full native cmd line. A QStringList argument escapes " as \",
                    // and cmd.exe then treats \" as part of the vcvars64.bat filename.
                    // call keeps cmd alive after the bat; parentheses keep & inside commandLine. Added: 24.11.2026
                    const QString winCmd = QStringLiteral("/d /s /c \"%1\"")
                        .arg(QString::fromUtf8(commandLine));
                    // Changed: 26.11.2026 — setNativeArguments leaves the inner quotes for cmd /s to strip.
                    process->setProgram(QStringLiteral("cmd.exe"));
                    process->setNativeArguments(winCmd);
                    process->start();
#else
                    // setNativeArguments is Windows-only, so Local_Win cannot start on this build.
                    delete process;
                    VirProtocol::AppendErr(response, "start failed");
                    return nullptr;
#endif
                }
                else
                {
                    process->start(QStringLiteral("wsl.exe"),
                        { QStringLiteral("-e"),
                          QStringLiteral("/bin/bash"),
                          QStringLiteral("-c"),
                          QString::fromUtf8(commandLine) });
                }

                if (!process->waitForStarted()) {
                    delete process;
                    VirProtocol::AppendErr(response, "start failed");
                    return nullptr;
                }

                // Changed: 02.12.2026 — Do not wait for the shell to exit. The PID frame
                // alone lets Command::Run store LastPid while the process is still alive.
                VirProtocol::AppendPid(response, process->processId());
                return process;
            }

            //-----
            // Function: AppendCmdOutput()
            // Date: 02.12.2026
            // Writes OUT after the shell has exited. Local_Win stays on the ANSI code page.
            //-----
            void AppendCmdOutput(
                QByteArray& response,
                QProcess& process,
                AL_Sim::Config::Item::ToolServer::EType toolType)
            {
                const QByteArray output = process.readAllStandardOutput();
                // Changed: 27.11.2026 — Local_Win output is the Windows ANSI code page.
                // WSL and Local_Linux output is UTF-8.
                if (toolType == AL_Sim::Config::Item::ToolServer::EType::Local_Win)
                {
                    // Changed: 26.11.2026 — cmd.exe writes the process ANSI code page onto the
                    // QProcess pipe (CP949 on Korean Windows). Append UTF-8 so Wire::ReadOUT
                    // fromUtf8 keeps Hangul instead of U+FFFD.
                    // Command text decoded from the Windows ANSI code page. Added: 26.11.2026
                    const QString outputText = QString::fromLocal8Bit(output);
                    VirProtocol::AppendOut(response, outputText.toUtf8());
                }
                else
                {
                    VirProtocol::AppendOut(response, output);
                }
            }

            //-----
            // Function: KillCmdTreeIfRunning()
            // Changed: 08.12.2026 — Socket-release cleanup only. Simulation Break All uses
            //   KillAllChildProcess (WSL/Local_Win host taskkill; Remote/Local_Linux Wire
            //   bash kill). This helper always kills the host QProcess PID when VirSocket
            //   disconnects or is destroyed; it does not replace Break All.
            // Date: 02.12.2026
            // Stops a shell that outlives the socket. An already finished shell is not signaled.
            //-----
            void KillCmdTreeIfRunning(QProcess& process)
            {
                if (process.state() == QProcess::NotRunning)
                    return;

                const qint64 pid = process.processId();
                if (pid > 0)
                {
#if (AWM_OS == AWM_OS_LINUX)
                    // Changed: 08.12.2026 — Host Linux QProcess PID for socket cleanup, not Break All.
                    // Same descendant walk Break All sends for a live PID. Added: 02.12.2026
                    const QString script = QStringLiteral(
                        "f(){ for c in $(pgrep -P \"$1\" 2>/dev/null); do f \"$c\"; done; "
                        "kill -9 \"$1\" 2>/dev/null; }; f %1").arg(pid);
                    QProcess killer;
                    killer.start(QStringLiteral("/bin/sh"), { QStringLiteral("-c"), script });
                    killer.waitForFinished(5000);
#else
                    // Changed: 08.12.2026 — Host Windows QProcess PID (Local_Win cmd.exe or WSL wsl.exe).
                    // Windows local and WSL: stop the process and every child. Added: 02.12.2026
                    QProcess killer;
                    killer.start(QStringLiteral("taskkill"),
                        { QStringLiteral("/F"), QStringLiteral("/T"), QStringLiteral("/PID"), QString::number(pid) });
                    killer.waitForFinished(5000);
#endif
                }

                if (process.state() != QProcess::NotRunning)
                {
                    process.kill();
                    process.waitForFinished(1000);
                }
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
