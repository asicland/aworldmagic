#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/AwmConsole.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Utils/String/Sh.h>

#include <AL_Behavior/Client/Make/Base_make.h>
#include <AL_Behavior/Factory.h>


namespace
{
    QStringList SplitShellCommandsForLog(const QString& fullCommand)
    {
        QStringList result;
        QString current;
        bool inDoubleQuote = false;
        bool inSingleQuote = false;

        for (const QChar c : fullCommand)
        {
            if ((c == QLatin1Char('"')) && !inSingleQuote)
            {
                inDoubleQuote = !inDoubleQuote;
                current += c;
            }
            else if ((c == QLatin1Char('\'')) && !inDoubleQuote)
            {
                inSingleQuote = !inSingleQuote;
                current += c;
            }
            else if ((c == QLatin1Char(';')) && !inDoubleQuote && !inSingleQuote)
            {
                const QString trimmed = current.trimmed();
                if (!trimmed.isEmpty())
                {
                    result.append(trimmed);
                }
                current.clear();
            }
            else
            {
                current += c;
            }
        }

        const QString trimmed = current.trimmed();
        if (!trimmed.isEmpty())
        {
            result.append(trimmed);
        }
        return result;
    }

    void AppendFormattedShellCommand(
        QStringList& msgList, const QString& headerLine, const QString& fullCommand)
    {
        msgList.append(headerLine);
        const QStringList steps = SplitShellCommandsForLog(fullCommand);
        int stepIndex = 1;
        for (const QString& step : steps)
        {
            msgList.append(QStringLiteral("      %1) %2").arg(stepIndex).arg(step));
            ++stepIndex;
        }
    }

    // Remote shell paths are Linux absolute paths; do not use QFileInfo (adds C:/ on Windows).
    QString PosixPathDirName(const QString& pathFileName)
    {
        const int slashIndex = pathFileName.lastIndexOf(QLatin1Char('/'));
        if (slashIndex <= 0)
        {
            return QString();
        }
        return pathFileName.left(slashIndex);
    }

    struct AnsiFilterContext
    {
        enum class StateKind : char
        {
            Normal,
            Esc,
            Csi,
            Osc,
        };

        StateKind State = StateKind::Normal;
        QByteArray Buffer;
        int EscapeStart = -1;

        void Reset()
        {
            State = StateKind::Normal;
            Buffer.clear();
            EscapeStart = -1;
        }
    };

    AnsiFilterContext& MonitorAnsiFilterContext()
    {
        thread_local AnsiFilterContext context;
        return context;
    }

    bool IsCsiFinalByte(char byte)
    {
        const auto unsignedByte = static_cast<unsigned char>(byte);
        return unsignedByte >= 0x40 && unsignedByte <= 0x7E;
    }

    bool IsEscTwoByteIntroducer(char byte)
    {
        return byte == '(' || byte == ')' || byte == '*' || byte == '+'
            || byte == '-' || byte == '.' || byte == '/';
    }

    QByteArray FilterAnsiEscapeSequences(AnsiFilterContext& context, const QByteArray& chunk)
    {
        if (!chunk.isEmpty())
        {
            context.Buffer.append(chunk);
        }

        QByteArray output;
        int index = 0;

        while (index < context.Buffer.size())
        {
            const char byte = context.Buffer.at(index);

            switch (context.State)
            {
            case AnsiFilterContext::StateKind::Normal:
                if (static_cast<unsigned char>(byte) == 0x1B)
                {
                    context.State = AnsiFilterContext::StateKind::Esc;
                    context.EscapeStart = index;
                    ++index;
                }
                else
                {
                    output.append(byte);
                    ++index;
                }
                break;

            case AnsiFilterContext::StateKind::Esc:
                if (byte == '[')
                {
                    context.State = AnsiFilterContext::StateKind::Csi;
                    ++index;
                }
                else if (byte == ']')
                {
                    context.State = AnsiFilterContext::StateKind::Osc;
                    ++index;
                }
                else if (IsEscTwoByteIntroducer(byte))
                {
                    if (index + 1 < context.Buffer.size())
                    {
                        index += 2;
                        context.State = AnsiFilterContext::StateKind::Normal;
                        context.EscapeStart = -1;
                    }
                    else
                    {
                        context.Buffer = context.Buffer.mid(context.EscapeStart);
                        return output;
                    }
                }
                else if (index + 1 < context.Buffer.size())
                {
                    index += 2;
                    context.State = AnsiFilterContext::StateKind::Normal;
                    context.EscapeStart = -1;
                }
                else
                {
                    context.Buffer = context.Buffer.mid(context.EscapeStart);
                    return output;
                }
                break;

            case AnsiFilterContext::StateKind::Csi:
                if (IsCsiFinalByte(byte))
                {
                    context.State = AnsiFilterContext::StateKind::Normal;
                    context.EscapeStart = -1;
                }
                ++index;
                break;

            case AnsiFilterContext::StateKind::Osc:
                if (byte == '\x07')
                {
                    context.State = AnsiFilterContext::StateKind::Normal;
                    context.EscapeStart = -1;
                    ++index;
                }
                else if (static_cast<unsigned char>(byte) == 0x1B)
                {
                    if (index + 1 < context.Buffer.size())
                    {
                        if (context.Buffer.at(index + 1) == '\\')
                        {
                            context.State = AnsiFilterContext::StateKind::Normal;
                            context.EscapeStart = -1;
                            index += 2;
                        }
                        else
                        {
                            ++index;
                        }
                    }
                    else
                    {
                        context.Buffer = context.Buffer.mid(context.EscapeStart);
                        return output;
                    }
                }
                else
                {
                    ++index;
                }
                break;
            }
        }

        if (context.State == AnsiFilterContext::StateKind::Normal)
        {
            context.Buffer.clear();
            context.EscapeStart = -1;
        }

        return output;
    }

    QByteArray FlushAnsiEscapePending(AnsiFilterContext& context)
    {
        const QByteArray tail = FilterAnsiEscapeSequences(context, QByteArray());
        context.Reset();
        return tail;
    }
}

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {

            //-----
            // Function: Base::Base()
            // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
            //-----
            Base::Base(
                const QString& srvAddr,
                int srvPortNum,
                EWorkType workType,
                QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
                : Client::Base(workType, srvAddr, srvPortNum, toolServer)
            {
                _ExportEnvMap.insert(QStringLiteral("MAIN_APP"), QStringLiteral("AWorldMagic"));
                _ExportEnvMap.insert(QStringLiteral("AWM_PRJ_VLNV_VENDOR"),
                    AwmProperties::Inst()->Project_Default()->Vendor());
            }

            void Base::AddExportEnv(const QString& env, const QString& value)
            {
                Q_ASSERT_X(!env.isEmpty(),
                    "Make::Base::AddExportEnv",
                    "export env name must not be empty");
                Q_ASSERT_X(!_ExportEnvMap.contains(env),
                    "Make::Base::AddExportEnv",
                    "duplicate export env key");
                _ExportEnvMap.insert(env, value);
            }

            void Base::DeleteExportEnv(const QString& env)
            {
                _ExportEnvMap.remove(env);
            }

            QString Base::WorkingPathName() const
            {
                return _WorkingPathName;
            }

            QString Base::DesignTopName() const
            {
                return _DesignTopName;
            }

            QString Base::GenCommandExport() const
            {
                return GenCommandExport(_ExportEnvMap);
            }

            QString Base::GenCommandExport(const QMap<QString, QString>& exportEnvMap) const
            {
                QStringList exportLines;
                for (auto it = exportEnvMap.constBegin(); it != exportEnvMap.constEnd(); ++it)
                {
                    if (it.key().isEmpty())
                    {
                        continue;
                    }
                    exportLines.append(QStringLiteral("export %1=%2").arg(it.key(), it.value()));
                }
                return exportLines.join(QLatin1Char(';'));
            }

            QString Base::BuildMakeRemoteShellCommand(
                const QString& makeCommand,
                const QString& remoteLogPathFileName,
                const QString& leadingExportCommands) const
            {
                return BuildMakeRemoteShellCommand(
                    makeCommand, remoteLogPathFileName, leadingExportCommands, _ExportEnvMap);
            }

            QString Base::BuildMakeRemoteShellCommand(
                const QString& makeCommand,
                const QString& remoteLogPathFileName,
                const QString& leadingExportCommands,
                const QMap<QString, QString>& exportEnvMap) const
            {
                const QString cmdChangeWorkDir = QStringLiteral("cd %1")
                    .arg(WorkingPathName());

                //setup remote log file
                const QString remoteLogDir = PosixPathDirName(remoteLogPathFileName);
                const QString cmdMakeDirRemoteLogPath = QStringLiteral("mkdir -p %1")
                    .arg(remoteLogDir);
                const QString cmdRemoveLogFile = QStringLiteral("[ -f '%1' ] && rm '%1'")
                    .arg(remoteLogPathFileName);
                const QString cmdTouchLogFile = QStringLiteral("touch '%1'")
                    .arg(remoteLogPathFileName);
                const QString cmdWaitLogFile = QStringLiteral(
                    "i=0; while [ ! -f '%1' ] && [ $i -lt 30 ]; do sleep 0.1; i=$((i+1)); done")
                    .arg(remoteLogPathFileName);

                //commadn run 
#if 0
                const QString cmdRun = QStringLiteral("%1 > %2  2>&1")
                    .arg(makeCommand)
                    .arg(remoteLogPathFileName);
#else

#if 1
                const QString cmdRun = QStringLiteral("script -q -f -c \"%1\" \"%2\" > /dev/null")
                    .arg(makeCommand)
                    .arg(remoteLogPathFileName);
#else
                const QString cmdRun = QStringLiteral("script -q -f -c \"%1\" \"%2\" ")
                    .arg(makeCommand)
                    .arg(remoteLogPathFileName);

#endif
#endif

                const QString cmdExports = GenCommandExport(exportEnvMap);

                QString fullCmd;
                if (!leadingExportCommands.isEmpty())
                {
                    fullCmd = leadingExportCommands + QStringLiteral(";");
                }

                fullCmd += cmdMakeDirRemoteLogPath;
                fullCmd += QStringLiteral(";") + cmdRemoveLogFile;
                fullCmd += QStringLiteral(";") + cmdTouchLogFile;
                fullCmd += QStringLiteral(";") + cmdWaitLogFile;

                fullCmd += QStringLiteral(";") + cmdChangeWorkDir;
                if (!cmdExports.isEmpty())
                {
                    fullCmd += QStringLiteral(";") + cmdExports;
                }
                fullCmd += QStringLiteral(";") + cmdRun;

                return fullCmd;
            }

            QString Base::BuildMakeRemoteShellCommand(
                const QString& makeCommand,
                int repeatIdx,
                int threadIndex,
                const QString& leadingExportCommands) const
            {
                return BuildMakeRemoteShellCommand(
                    makeCommand,
                    RemoteLogPathFileName(repeatIdx, threadIndex),
                    leadingExportCommands);
            }

            QString Base::BuildMakeRemoteShellCommand(
                const QString& makeCommand,
                int repeatIdx,
                int threadIndex,
                const QString& leadingExportCommands,
                const QMap<QString, QString>& exportEnvMap) const
            {
                return BuildMakeRemoteShellCommand(
                    makeCommand,
                    RemoteLogPathFileName(repeatIdx, threadIndex),
                    leadingExportCommands,
                    exportEnvMap);
            }

            int Base::GetParallelWorkerCount() const
            {
                return 2;
            }

            int Base::GetRoundCount() const
            {
                return 1;
            }

            int Base::GetParallelWorkerCountForRound(int roundIdx) const
            {
                Q_UNUSED(roundIdx);
                return GetParallelWorkerCount();
            }

            //-----
            // Function: Base::ServicePrepare()
            // Changed: 20.11.2026 — Clear _BreakRequested so a later RunAsync is not born stopped.
            //-----
            void Base::ServicePrepare()
            {
                // Changed: 20.11.2026 — A previous Break() must not stop this run's monitor.
                _BreakRequested.store(false);

                Client::Base::ServicePrepare();

                QStringList msgList;
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);

                msgList.clear();
                msgList.append(QStringLiteral("=================================================="));
                msgList.append(QStringLiteral("Starting %1").arg(AwmConst::Inst()->ConvertEWorkTypeToString(this->eWorkType())));
                for (auto it = _ExportEnvMap.constBegin(); it != _ExportEnvMap.constEnd(); ++it)
                {
                    if (it.key().isEmpty())
                    {
                        continue;
                    }
                    msgList.append(QStringLiteral("  export %1=%2").arg(it.key(), it.value()));
                }
                for (int repeatIdx = 0; repeatIdx < this->GetRoundCount(); ++repeatIdx)
                {
                    const int workersThisRound = this->GetParallelWorkerCountForRound(repeatIdx);
                    for (int threadIndex = 0; threadIndex < workersThisRound; ++threadIndex)
                    {
                        QSharedPointer<Protocol::Command> command =
                            this->Command(repeatIdx, threadIndex);
                        if (command.isNull())
                        {
                            continue;
                        }
                        AppendFormattedShellCommand(
                            msgList,
                            QStringLiteral("  [round=%1 worker=%2]")
                                .arg(repeatIdx)
                                .arg(threadIndex),
                            command->GetCommandString());
                    }
                }
                msgList.append(QStringLiteral("=================================================="));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);
            }

            void Base::ServiceAllThreadFinished(int repeatIdx)
            {
#if 0
                const int lastRoundIdx = this->GetRoundCount() - 1;
                if (repeatIdx != lastRoundIdx) {
                    return;
                }

                QStringList msgList;
                msgList.append(QStringLiteral("======== %1 Done ========").arg(AwmConst::Inst()->ConvertEWorkTypeToString(this->eWorkType())));
                msgList.append(QStringLiteral("  Summary: %1 error(s) in total.")
                    .arg(_ErrorCount));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, msgList);

                msgList.clear();
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                msgList.append(QStringLiteral(" "));
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Seperator, msgList);
#endif
            }

            bool Base::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                bool bRet;

                if ((repeatIdx == 0) && (threadIndex == 0))
                {
                    bRet = this->ServiceMonitor(wire, 0, 1);
                }
                else
                {
                    this->ServiceCommand(wire, repeatIdx, threadIndex);
                    bRet = true;
                }

                return bRet;
            }

            QStringList Base::ServiceCommand(
                QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
            {
                QSharedPointer<Protocol::Command> command = this->Command(repeatIdx, threadIndex);
                if (command.isNull())
                {
                    return QStringList();
                }

                QStringList resultList = command->Run(wire);
                emit AwmSignal::GetInst()->signalLogWorkList(this->eWorkType(), ELogType::Info, resultList);

                return resultList;
            }

            //-----
            // Function: Base::WaitForRemoteLogFileExists()
            // Changed: 26.11.2026 — Windows local tool server uses cmd if exist via
            // Sh::GenFileExistsCheckCommand; remote and Linux keep bash [ -f ].
            // Changed: 20.11.2026 — Return false when Break() sets _BreakRequested so the
            // monitor leaves during the 10s startup wait.
            // Changed: 13.09.2026 — Existence only (do not wait for empty). Blocking on
            // EMPTY delayed GetFileData so the console dumped all lines at job end.
            // Leftover Script done is ignored until ServiceMonitor arms this-run log.
            //-----
            bool Base::WaitForRemoteLogFileExists(
                QSharedPointer<Protocol::Wire> wire, const QString& remoteLogPathFileName)
            {
            #if (AWM_OS == AWM_OS_WIN)
                // Local_Win uses cmd if exist. Remote, WSL, and Local_Linux use bash [ -f ].
                const auto toolType = ToolServerType();
                EOS checkOs = EOS::Linux;
                if (toolType == AL_Sim::Config::Item::ToolServer::EType::Local_Win)
                {
                    checkOs = EOS::Windows;
                }
            #else
                const EOS checkOs = EOS::Linux;
            #endif
                const QString checkCmd = AL_Comm::Utils::String::Sh::GenFileExistsCheckCommand(
                    checkOs, remoteLogPathFileName);

                QElapsedTimer waitTimer;
                waitTimer.start();

                while (waitTimer.elapsed() < 10'000)
                {
                    // Changed: 20.11.2026 — Do not log "not found" when Break All stopped the wait.
                    if (_BreakRequested.load())
                    {
                        return false;
                    }
                    Protocol::Command command(this->eWorkType(), checkCmd);
                    const QStringList resultList = command.Run(wire);
                    for (const QString& line : resultList)
                    {
                        if (line.trimmed() == QStringLiteral("OK"))
                        {
                            return true;
                        }
                    }
                    QThread::msleep(100);
                }

                const QString msg = QStringLiteral("Remote log file not found after 10s: %1")
                    .arg(remoteLogPathFileName);
                emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Error, msg);
                return false;
            }

            //-----
            // Function: Base::MonitorLogIndicatesFinished()
            // Date: 12.09.2026
            // Default: keep polling until IsServiceFinished (subclasses may override).
            //-----
            bool Base::MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const
            {
                Q_UNUSED(filteredChunk);
                return false;
            }

            //-----
            // Function: Base::ServiceMonitor()
            // Changed: 08.12.2026 — WSL reads through ServiceMonitor_WSL. Every other
            // tool server keeps the previous body in ServiceMonitor_Default.
            //-----
            bool Base::ServiceMonitor(
                QSharedPointer<Protocol::Wire> wire, int commandRepeatIdx, int commandThreadIndex)
            {
                if (ToolServerType() == AL_Sim::Config::Item::ToolServer::EType::WSL)
                {
                    return ServiceMonitor_WSL(wire, commandRepeatIdx, commandThreadIndex);
                }
                return ServiceMonitor_Default(wire, commandRepeatIdx, commandThreadIndex);
            }

            //-----
            // Function: Base::ServiceMonitor_Default()
            // Changed: 08.12.2026 — Renamed from ServiceMonitor(). Behavior is unchanged.
            // WSL no longer enters this function.
            // Changed: 26.11.2026 — Skip local WriteOnly|Truncate mirror when
            // !IsToolServerRemote(); GET still feeds the console.
            // Changed: 20.11.2026 — Leave the poll and skip the 5s flush when Break()
            // sets _BreakRequested. Bytes already written stay in the local log.
            // Changed: 12.09.2026 — Stop early when MonitorLogIndicatesFinished; skip long
            // post-exit flush if the log already carried the finish trailer.
            // Changed: 12.09.2026 — Break flush loop as soon as finishedByLog; use rolling
            // window so "Script done on" split across chunks still matches.
            // Changed: 13.09.2026 — Print and honor Script done only after this-run log is
            // armed (empty, shrink, or growth). Avoids leftover Script done and EMPTY-wait hang.
            // Changed: 13.09.2026 — If remote log shrinks after this run already streamed
            // progress (Break/pkill), keep local log — do not armThisRunLog/resize(0).
            //-----
            bool Base::ServiceMonitor_Default(
                QSharedPointer<Protocol::Wire> wire, int commandRepeatIdx, int commandThreadIndex)
            {
                const QString localLogPathFileName =
                    LocalLogPathFileName(commandRepeatIdx, commandThreadIndex);
                const QString remoteLogPathFileName =
                    RemoteLogPathFileName(commandRepeatIdx, commandThreadIndex);
                if (localLogPathFileName.isEmpty() || remoteLogPathFileName.isEmpty())
                {
                    return false;
                }

                int beforeFileSize = 0;
                int curPos = 0;
                // True when a subclass reports finish from log content (e.g. Script done). Added: 12.09.2026
                bool finishedByLog = false;
                // Tail of prior filtered chunk for finish-marker spanning chunk boundaries. Added: 12.09.2026
                QByteArray finishMarkerTail;
                constexpr int finishMarkerTailMax = 32;
                // This-run log only: leftover Script done must not stop or dump the console. Added: 13.09.2026
                bool armed = false;
                int prevObservedSize = -1;

                QElapsedTimer logTimer;
                logTimer.start();

                AwmConsole::GetInst()->Show();

                // Changed: 26.11.2026 — Local tool server (VirSocket): local and remote log
                // paths are the same file. Skip WriteOnly|Truncate mirror open so Windows
                // does not hit a sharing violation while make_tb writes the log. Console
                // still streams from GET via PrintMonitorLogChunk.
                QFile localLogFile(localLogPathFileName);
                bool canWriteLocalLog = false;
                if (IsToolServerRemote())
                {
                    QFileInfo localLogFileInfo(localLogPathFileName);
                    QDir().mkpath(localLogFileInfo.absolutePath());

                    canWriteLocalLog = localLogFile.open(QIODevice::WriteOnly | QIODevice::Truncate);
                    if (!canWriteLocalLog) {
                        qWarning() << "Cannot open local log file:" << localLogPathFileName << localLogFile.errorString();
                    }
                }

                AwmConsole::GetInst()->ClearScreen();
                MonitorAnsiFilterContext().Reset();

                if (!WaitForRemoteLogFileExists(wire, remoteLogPathFileName))
                {
                    if (canWriteLocalLog)
                    {
                        localLogFile.close();
                    }
                    return false;
                }

                QString s;
                if (ToolServerType() == AL_Sim::Config::Item::ToolServer::EType::WSL)
                {
                    s = localLogPathFileName;
                }
                else
                {
					s = remoteLogPathFileName;
                }
                Protocol::FileDownloader resultLogFileDownloader(this->eWorkType(), s, localLogPathFileName);

                AnsiFilterContext& ansiFilterContext = MonitorAnsiFilterContext();
                const auto writeFilteredMonitorChunk =
                    [this, &ansiFilterContext, &localLogFile, canWriteLocalLog, &finishedByLog,
                     &finishMarkerTail](const QByteArray& byteArr)
                    {
                        const QByteArray filteredByteArr =
                            FilterAnsiEscapeSequences(ansiFilterContext, byteArr);

                        this->PrintMonitorLogChunk(filteredByteArr);
                        if (canWriteLocalLog)
                        {
                            localLogFile.write(filteredByteArr);
                            // Changed: 13.09.2026 — Flush so Break/kill does not lose buffered console text.
                            localLogFile.flush();
                        }
                        // Changed: 12.09.2026 — Rolling tail + chunk so finish markers survive splits.
                        const QByteArray markerWindow = finishMarkerTail + filteredByteArr;
                        if (this->MonitorLogIndicatesFinished(markerWindow))
                        {
                            finishedByLog = true;
                        }
                        if (markerWindow.size() > finishMarkerTailMax)
                        {
                            finishMarkerTail = markerWindow.right(finishMarkerTailMax);
                        }
                        else
                        {
                            finishMarkerTail = markerWindow;
                        }
                    };

                // Changed: 13.09.2026 — Gate console + Script done on this-run log (rm/touch or growth).
                const auto armThisRunLog = [&]()
                {
                    armed = true;
                    curPos = 0;
                    beforeFileSize = 0;
                    finishedByLog = false;
                    finishMarkerTail.clear();
                    ansiFilterContext.Reset();
                    if (canWriteLocalLog)
                    {
                        localLogFile.resize(0);
                    }
                };

                // Changed: 20.11.2026 — Also stop when Break All sets _BreakRequested.
                while (!this->IsServiceFinished(commandRepeatIdx, commandThreadIndex)
                    && !finishedByLog
                    && !_BreakRequested.load()) {

                    int fileSize = static_cast<int>(resultLogFileDownloader.GetFileSize(wire));
                    if (fileSize < 0) {
                        fileSize = 0;
                    }

                    // Changed: 20.11.2026 — Leave after the in-flight size GET. Do not start GetFileData.
                    if (_BreakRequested.load())
                    {
                        break;
                    }

                    if (fileSize == 0
                        || (beforeFileSize > 0 && fileSize < beforeFileSize)
                        || (prevObservedSize > 0 && fileSize < prevObservedSize))
                    {
                        const bool shrunk = (beforeFileSize > 0 && fileSize < beforeFileSize)
                            || (prevObservedSize > 0 && fileSize < prevObservedSize);
                        // Changed: 13.09.2026 — Armed + already streamed: remote shrink means
                        // Break/pkill (or crashed writer). Keep local log; stop monitor loop.
                        if (armed && (beforeFileSize > 0 || curPos > 0)
                            && (shrunk || fileSize == 0))
                        {
                            finishedByLog = true;
                            break;
                        }
                        if (!armed || shrunk)
                        {
                            armThisRunLog();
                        }
                    }
                    else if (!armed)
                    {
                        if (prevObservedSize >= 0 && fileSize > prevObservedSize)
                        {
                            armThisRunLog();
                        }
                        else
                        {
                            prevObservedSize = fileSize;
                            QThread::msleep(10);
                            continue;
                        }
                    }

                    if (armed && fileSize > beforeFileSize) {

                        QByteArray byteArr;
                        int rdSize = fileSize - beforeFileSize;

                        resultLogFileDownloader.GetFileData(wire, curPos, rdSize, byteArr);

                        curPos += rdSize;
                        beforeFileSize = fileSize;

                        writeFilteredMonitorChunk(byteArr);
                    }

                    prevObservedSize = fileSize;

                    if (logTimer.elapsed() >= 10'000) {
                        QString msg = QStringLiteral("downloaded=%1 bytes")
                            .arg(beforeFileSize);

                        emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Info, msg);
                        logTimer.restart();
                    }

                    QThread::msleep(10);
                }

                // Changed: 20.11.2026 — Break All: keep bytes already written. Skip arm truncate,
                // the 50x100ms flush, and the extra GetFileSize.
                // Changed: 13.09.2026 — Windows remote: a fast compile can finish while
                // the monitor is still watching the leftover log size (unarmed). After the
                // command thread ends, the remote file is this run — arm and download it.
                if (!_BreakRequested.load() && !armed) {
                    armThisRunLog();
                }

                // Changed: 12.09.2026 — Skip long flush when log already shows Script done trailer.
                // Remote log files may flush after the command process exits.
                // Changed: 12.09.2026 — Stop flush immediately once finishedByLog is set.
                // Changed: 13.09.2026 — Do not flush a leftover previous-run log (!armed).
                if (!_BreakRequested.load() && armed && !finishedByLog) {
                    for (int attempt = 0; attempt < 50; ++attempt) {
                        int fileSize = resultLogFileDownloader.GetFileSize(wire);
                        if (fileSize > beforeFileSize) {
                            QByteArray byteArr;
                            const int rdSize = fileSize - beforeFileSize;

                            resultLogFileDownloader.GetFileData(wire, curPos, rdSize, byteArr);

                            curPos += rdSize;
                            beforeFileSize = fileSize;

                            writeFilteredMonitorChunk(byteArr);
                        }

                        if (finishedByLog) {
                            break;
                        }

                        if (attempt + 1 < 50) {
                            QThread::msleep(100);
                        }
                    }
                }

                if (!_BreakRequested.load() && armed) {
                    int fileSize = resultLogFileDownloader.GetFileSize(wire);
                    if (fileSize > beforeFileSize) {

                        QByteArray byteArr;
                        int rdSize = fileSize - beforeFileSize;

                        resultLogFileDownloader.GetFileData(wire, curPos, rdSize, byteArr);

                        curPos += rdSize;
                        beforeFileSize = fileSize;

                        writeFilteredMonitorChunk(byteArr);
                    }

                    const QByteArray flushedByteArr = FlushAnsiEscapePending(ansiFilterContext);
                    if (!flushedByteArr.isEmpty())
                    {
                        this->PrintMonitorLogChunk(flushedByteArr);
                        if (canWriteLocalLog)
                        {
                            localLogFile.write(flushedByteArr);
                        }
                        // Changed: 12.09.2026 — Also check finish marker in ANSI pending flush.
                        if (this->MonitorLogIndicatesFinished(finishMarkerTail + flushedByteArr))
                        {
                            finishedByLog = true;
                        }
                    }
                }

                this->FlushMonitorLogToConsole();

                if (canWriteLocalLog) {
                    localLogFile.flush();
                    localLogFile.close();
                }

                return true;
            }

            //-----
            // Function: Base::ServiceMonitor_WSL()
            // Changed: 08.12.2026 — Wait with QFileInfo and read with QFile. Do not use
            // WaitForRemoteLogFileExists or FileDownloader for this local disk log.
            // Changed: 08.12.2026 — Read only the local log. The previous file is already
            // deleted, so an existing file is this task. Drop the remote path, the
            // shrink/zero stop, and the periodic downloaded-byte log.
            // Date: 08.12.2026
            // Read a WSL log from offset 0 as soon as its size is non-zero, then append
            // only later growth. A finished log no longer waits for a second larger sample.
            //-----
            bool Base::ServiceMonitor_WSL(
                QSharedPointer<Protocol::Wire> wire, int commandRepeatIdx, int commandThreadIndex)
            {
                // Changed: 08.12.2026 — wire stays for the dispatcher. This function reads
                // the local disk file and does not use the agent connection.
                Q_UNUSED(wire);

                const QString localLogPathFileName =
                    LocalLogPathFileName(commandRepeatIdx, commandThreadIndex);
                if (localLogPathFileName.isEmpty())
                {
                    return false;
                }

                int beforeFileSize = 0;
                int curPos = 0;
                bool finishedByLog = false;
                QByteArray finishMarkerTail;
                constexpr int finishMarkerTailMax = 32;

                AwmConsole::GetInst()->Show();
                AwmConsole::GetInst()->ClearScreen();
                MonitorAnsiFilterContext().Reset();

                // Changed: 08.12.2026 — Existence is a local QFileInfo check. The previous
                // log is deleted before this service, so a file that appears is this task.
                // Changed: 08.12.2026 — Previous log is deleted before this service.
                // Wait on the local path; a file that appears is this task.
                QFileInfo localLogFileInfo(localLogPathFileName);
                QElapsedTimer waitTimer;
                waitTimer.start();
                while (waitTimer.elapsed() < 10'000)
                {
                    if (_BreakRequested.load())
                    {
                        return false;
                    }
                    localLogFileInfo.refresh();
                    if (localLogFileInfo.exists())
                    {
                        break;
                    }
                    QThread::msleep(100);
                }
                localLogFileInfo.refresh();
                if (!localLogFileInfo.exists())
                {
                    const QString msg = QStringLiteral("Local log file not found after 10s: %1")
                        .arg(localLogPathFileName);
                    emit AwmSignal::GetInst()->signalLogWork(this->eWorkType(), ELogType::Error, msg);
                    return false;
                }

                // Changed: 08.12.2026 — Open ReadOnly on the local disk. Do not truncate.
                QFile localLogFile(localLogPathFileName);
                if (!localLogFile.open(QIODevice::ReadOnly))
                {
                    qWarning() << "Cannot open local log file:" << localLogPathFileName
                        << localLogFile.errorString();
                    return false;
                }

                AnsiFilterContext& ansiFilterContext = MonitorAnsiFilterContext();
                const auto writeFilteredMonitorChunk =
                    [this, &ansiFilterContext, &finishedByLog, &finishMarkerTail, finishMarkerTailMax](
                        const QByteArray& byteArr)
                    {
                        const QByteArray filteredByteArr =
                            FilterAnsiEscapeSequences(ansiFilterContext, byteArr);

                        this->PrintMonitorLogChunk(filteredByteArr);
                        const QByteArray markerWindow = finishMarkerTail + filteredByteArr;
                        if (this->MonitorLogIndicatesFinished(markerWindow))
                        {
                            finishedByLog = true;
                        }
                        if (markerWindow.size() > finishMarkerTailMax)
                        {
                            finishMarkerTail = markerWindow.right(finishMarkerTailMax);
                        }
                        else
                        {
                            finishMarkerTail = markerWindow;
                        }
                    };

                // Changed: 08.12.2026 — Size comes from QFileInfo::refresh(). New bytes are
                // read with QFile::seek and QFile::read. A short read advances only the
                // bytes actually returned so the next poll does not skip them.
                const auto readGrownLocalBytes = [&]()
                {
                    localLogFileInfo.refresh();
                    int fileSize = static_cast<int>(localLogFileInfo.size());
                    if (fileSize < 0)
                    {
                        fileSize = 0;
                    }
                    if (fileSize <= beforeFileSize)
                    {
                        return;
                    }

                    const int rdSize = fileSize - beforeFileSize;
                    if (!localLogFile.seek(curPos))
                    {
                        return;
                    }

                    const QByteArray byteArr = localLogFile.read(rdSize);
                    if (byteArr.isEmpty())
                    {
                        return;
                    }

                    curPos += static_cast<int>(byteArr.size());
                    beforeFileSize = curPos;
                    writeFilteredMonitorChunk(byteArr);
                };

                // Changed: 08.12.2026 — Stop only when the command ends, Script done is
                // seen, or Break is set. A shrink or a zero size is not a previous log.
                while (!this->IsServiceFinished(commandRepeatIdx, commandThreadIndex)
                    && !finishedByLog
                    && !_BreakRequested.load())
                {
                    readGrownLocalBytes();
                    QThread::msleep(10);
                }

                if (!_BreakRequested.load() && !finishedByLog)
                {
                    for (int attempt = 0; attempt < 50; ++attempt)
                    {
                        readGrownLocalBytes();

                        if (finishedByLog)
                        {
                            break;
                        }

                        if (attempt + 1 < 50)
                        {
                            QThread::msleep(100);
                        }
                    }
                }

                if (!_BreakRequested.load())
                {
                    readGrownLocalBytes();

                    const QByteArray flushedByteArr = FlushAnsiEscapePending(ansiFilterContext);
                    if (!flushedByteArr.isEmpty())
                    {
                        this->PrintMonitorLogChunk(flushedByteArr);
                        if (this->MonitorLogIndicatesFinished(finishMarkerTail + flushedByteArr))
                        {
                            finishedByLog = true;
                        }
                    }
                }

                localLogFile.close();
                this->FlushMonitorLogToConsole();
                return true;
            }

            //-----
            // Function: Base::Break()
            // Changed: 20.11.2026 — Set _BreakRequested before killing remote children so
            // the monitor worker leaves ServiceMonitor without the 5s flush.
            //-----
            bool Base::Break()
            {
                // Changed: 20.11.2026 — Wake the monitor thread. The remote kill below is unchanged.
                _BreakRequested.store(true);

                for (int repeatIdx = 0; repeatIdx < this->GetRoundCount(); ++repeatIdx)
                {
                    const int workersThisRound = this->GetParallelWorkerCountForRound(repeatIdx);
                    for (int threadIndex = 0; threadIndex < workersThisRound; ++threadIndex)
                    {
                        QSharedPointer<Protocol::Command> command =
                            this->Command(repeatIdx, threadIndex);
                        if (command.isNull())
                        {
                            continue;
                        }
                        if (command->IsValidLastPid() && !command->IsFinish())
                        {
                            // Changed: 30.11.2026 — Pass the tool server stored on this client.
                            auto cliCmd = AL_Behavior::Client::Factory::KillAllChildProcess(
                                this->ServerAddr(), this->ServerPortNum(), this->eWorkType(),
                                command->GetLastPid(), this->LoadedToolServer());
                            cliCmd->RunAsync();
                        }
                    }
                }
                return true;
            }

        } // end of 'namespace Make'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
