#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Client/AwmSocket/VirDispatch.h>
#include <AL_Behavior/Client/AwmSocket/VirHandlers.h>
#include <AL_Behavior/Client/AwmSocket/VirProtocol.h>
#include <AL_Behavior/Client/AwmSocket/VirSocket.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace AwmSocket
        {
            struct VirSocket::CmdState
            {
                QProcess* _Process = nullptr;
                AL_Sim::Config::Item::ToolServer::EType _ToolType =
                    AL_Sim::Config::Item::ToolServer::EType::Remote;
                bool _OutAppended = false;
            };

            //-----
            // Function: VirSocket::VirSocket()
            // Date: 30.11.2026
            // Stores the loaded tool-server type. A null pointer stores Remote so a
            // CMD on that socket fails to start instead of reading awm.sim_cfg.json.
            //-----
            VirSocket::VirSocket(QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : _ToolServerType(toolServer.isNull()
                    ? AL_Sim::Config::Item::ToolServer::EType::Remote
                    : toolServer->GetType())
            {
            }

            //-----
            // Function: VirSocket::~VirSocket()
            // Date: 02.12.2026
            // Kills a shell that is still running, then drops it. A finished shell is only deleted.
            //-----
            VirSocket::~VirSocket()
            {
                ReleaseCmdState();
            }

            //-----
            // Function: VirSocket::ReleaseCmdState()
            // Date: 02.12.2026
            // Kills a shell that outlives the socket. A finished shell is deleted with no signal.
            //-----
            void VirSocket::ReleaseCmdState()
            {
                if (_CmdState == nullptr)
                    return;

                if (_CmdState->_Process != nullptr)
                {
                    KillCmdTreeIfRunning(*_CmdState->_Process);
                    delete _CmdState->_Process;
                    _CmdState->_Process = nullptr;
                }

                delete _CmdState;
                _CmdState = nullptr;
            }

            //-----
            // Function: VirSocket::EnsureResponseReady()
            // Changed: 02.12.2026 — CMD returns the PID frame as soon as the shell starts.
            // OUT is appended only after the shell exits, without moving the read position.
            //-----
            void VirSocket::EnsureResponseReady()
            {
                if (_ResponseReadPos < _ResponseBuffer.size())
                    return;

                if (_CmdState != nullptr && _CmdState->_Process != nullptr && !_CmdState->_OutAppended)
                {
                    // Changed: 02.12.2026 — Do not block. A zero timeout reaps the shell after
                    // Break All kills it, and drains stdout before OUT is appended.
                    // True when a previous poll already reaped the shell. Added: 02.12.2026
                    const bool alreadyExited =
                        _CmdState->_Process->state() == QProcess::NotRunning;
                    // True when this poll reaped the shell without waiting. Added: 02.12.2026
                    const bool justExited = !alreadyExited
                        && _CmdState->_Process->waitForFinished(0);
                    if (!alreadyExited && !justExited)
                        return;

                    // Changed: 02.12.2026 — Skip a second OUT append if waitForFinished re-entered.
                    if (_CmdState->_OutAppended)
                        return;

                    _CmdState->_OutAppended = true;
                    AppendCmdOutput(_ResponseBuffer, *_CmdState->_Process, _CmdState->_ToolType);
                    return;
                }

                if (_RequestBuffer.isEmpty())
                    return;

                if (_CmdState != nullptr)
                    ReleaseCmdState();

                VirProtocol::RequestReader reader(_RequestBuffer);
                QByteArray typeLine;
                if (!reader.ReadLine(typeLine))
                {
                    QByteArray response;
                    VirProtocol::AppendErr(response, "read type failed");
                    _ResponseBuffer = response;
                    _RequestBuffer.clear();
                    _ResponseReadPos = 0;
                    return;
                }

                // Changed: 02.12.2026 — Start CMD here so the PID is visible before the shell exits.
                if (typeLine.trimmed() == "CMD")
                {
                    QByteArray response;
                    // Null when the shell failed to start and response is ERR. Added: 02.12.2026
                    QProcess* process = StartCmdRequest(reader, _ToolServerType, response);
                    _ResponseBuffer = response;
                    _RequestBuffer.clear();
                    _ResponseReadPos = 0;
                    if (process != nullptr)
                    {
                        _CmdState = new CmdState();
                        _CmdState->_Process = process;
                        _CmdState->_ToolType = _ToolServerType;
                        _CmdState->_OutAppended = false;
                    }
                    return;
                }

                // Changed: 30.11.2026 — GET and PUT keep the stored tool-server type.
                _ResponseBuffer = ProcessRequest(_RequestBuffer, _ToolServerType);
                _RequestBuffer.clear();
                _ResponseReadPos = 0;
            }

            //-----
            // Function: VirSocket::Connect()
            // Changed: 02.12.2026 — Release a shell still owned by this socket before reuse.
            //-----
            bool VirSocket::Connect(const QString& host, quint16 port, int connectTimeoutMs)
            {
                Q_UNUSED(host);
                Q_UNUSED(port);
                Q_UNUSED(connectTimeoutMs);

                ReleaseCmdState();
                _Connected = true;
                _RequestBuffer.clear();
                _ResponseBuffer.clear();
                _ResponseReadPos = 0;
                return true;
            }

            //-----
            // Function: VirSocket::Disconnect()
            // Changed: 02.12.2026 — Kill a shell that is still running when the socket closes.
            //-----
            void VirSocket::Disconnect()
            {
                ReleaseCmdState();
                _Connected = false;
                _RequestBuffer.clear();
                _ResponseBuffer.clear();
                _ResponseReadPos = 0;
            }

            bool VirSocket::WaitForDisconnected(int msecs)
            {
                Q_UNUSED(msecs);
                return true;
            }

            bool VirSocket::IsDisconnected() const
            {
                return !_Connected;
            }

            qint64 VirSocket::Write(const char* data, qint64 size)
            {
                if (!_Connected || size <= 0)
                    return -1;

                _RequestBuffer.append(data, static_cast<int>(size));
                return size;
            }

            bool VirSocket::WaitForBytesWritten(int msecs)
            {
                Q_UNUSED(msecs);
                return _Connected;
            }

            QByteArray VirSocket::Read(qint64 maxSize)
            {
                if (!_Connected || maxSize <= 0)
                    return {};

                EnsureResponseReady();

                if (_ResponseReadPos >= _ResponseBuffer.size())
                    return {};

                const qint64 avail = _ResponseBuffer.size() - _ResponseReadPos;
                const qint64 toRead = qMin(maxSize, avail);
                const QByteArray out = _ResponseBuffer.mid(
                    static_cast<int>(_ResponseReadPos),
                    static_cast<int>(toRead));
                _ResponseReadPos += toRead;
                return out;
            }

            qint64 VirSocket::BytesAvailable() const
            {
                if (!_Connected)
                    return 0;

                const_cast<VirSocket*>(this)->EnsureResponseReady();

                if (_ResponseReadPos < _ResponseBuffer.size())
                    return _ResponseBuffer.size() - _ResponseReadPos;

                return 0;
            }

            bool VirSocket::WaitForReadyRead(int msecs)
            {
                Q_UNUSED(msecs);
                if (!_Connected)
                    return false;

                EnsureResponseReady();
                return _ResponseReadPos < _ResponseBuffer.size();
            }

            QByteArray VirSocket::ReadAll()
            {
                if (!_Connected)
                    return {};

                EnsureResponseReady();

                if (_ResponseReadPos >= _ResponseBuffer.size())
                    return {};

                const QByteArray out = _ResponseBuffer.mid(static_cast<int>(_ResponseReadPos));
                _ResponseReadPos = _ResponseBuffer.size();
                return out;
            }

        }; // namespace AwmSocket
    }; // namespace Client
}; // namespace AL_Behavior
