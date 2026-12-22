#pragma once

#include <AL_Behavior/Client/AwmSocket/VirProtocol.h>
#include <AL_Sim/Header.h>
#include <QByteArray>

class QProcess;

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            // Changed: 02.12.2026 — Split from ProcessCmdRequest. The PID frame is
            // returned after waitForStarted. The caller owns the process until the
            // shell exits, then AppendCmdOutput writes OUT.
            // Changed: 30.11.2026 — toolType is the type stored on VirSocket.
            /*!
             * Start a local or WSL shell and return only the PID frame.
             * Added: 02.12.2026
             *
             * Remote and a failed start return nullptr. response is then a finished
             * ERR frame. A non-null process is running, and response holds only the
             * PID frame so Break All can read LastPid before the shell exits.
             *
             * @param [in] reader CMD body positioned after the type line.
             * @param [in] toolType Tool server type stored on VirSocket.
             * @param [out] response PID frame, or ERR when the shell does not start.
             * @return Running process owned by the caller. Null when response is ERR.
             */
            QProcess* StartCmdRequest(
                VirProtocol::RequestReader& reader,
                AL_Sim::Config::Item::ToolServer::EType toolType,
                QByteArray& response);

            /*!
             * Append the OUT frame for a shell that has already exited.
             * Added: 02.12.2026
             *
             * The header, byte count, and body are written together so ReadOUT does
             * not time out between them.
             *
             * @param [out] response Buffer that already holds the consumed PID frame.
             * @param [in] process Shell that has exited.
             * @param [in] toolType Tool server type that selects the output encoding.
             */
            void AppendCmdOutput(
                QByteArray& response,
                QProcess& process,
                AL_Sim::Config::Item::ToolServer::EType toolType);

            /*!
             * Kill a shell and its descendants when the socket goes away first.
             * Changed: 08.12.2026 — VirSocket release cleanup only. Break All uses
             * KillAllChildProcess instead.
             * Added: 02.12.2026
             *
             * A process that has already exited is left untouched. Kills the host
             * QProcess PID (taskkill on Windows, bash walk on Linux).
             *
             * @param [in] process Shell started by StartCmdRequest.
             */
            void KillCmdTreeIfRunning(QProcess& process);

            QByteArray ProcessGetRequest(VirProtocol::RequestReader& reader);
            QByteArray ProcessPutRequest(VirProtocol::RequestReader& reader);

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
