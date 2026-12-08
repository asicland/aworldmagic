#pragma once

#include <AL_Behavior/Client/Base.h>
#include <AL_Comm/VLNV.h>

#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            class Base : public Client::Base
            {
            private:
                int _ErrorCount = 0;

                //! Break All asks the monitor worker to return without the post-exit flush. Added: 20.11.2026
                std::atomic<bool> _BreakRequested{false};

                // Changed: 13.09.2026 — Existence only so ServiceMonitor can stream immediately.
                bool WaitForRemoteLogFileExists(
                    QSharedPointer<Protocol::Wire> wire, const QString& remoteLogPathFileName);

                /*!
                 * Monitor a remote or local log with the historical arming rules.
                 * Added: 08.12.2026
                 *
                 * Moved from ServiceMonitor(). A stable non-zero size is not read until
                 * the file grows, shrinks, or becomes empty, so a leftover Script done
                 * trailer is not treated as this run.
                 *
                 * @param [in] wire Agent connection.
                 * @param [in] commandRepeatIdx Round index of the command worker.
                 * @param [in] commandThreadIndex Thread index of the command worker.
                 * @return False when a log path is empty or the log does not appear within 10s.
                 */
                bool ServiceMonitor_Default(
                    QSharedPointer<Protocol::Wire> wire,
                    int commandRepeatIdx,
                    int commandThreadIndex);

                // Changed: 08.12.2026 — Read the local disk log with QFile. The agent is not used to fetch the file.
                // Changed: 08.12.2026 — Local log only. The previous file is deleted before
                // this runs, so an existing file is this task. Stop on command end, Script done, or Break.
                /*!
                 * Monitor a WSL log, including bytes already on disk when the file is first seen.
                 * Added: 08.12.2026
                 *
                 * The previous log is deleted before this runs, so a file that exists is this
                 * task. The file is read with QFile on the local disk. The agent is not used to
                 * fetch it. The first size greater than zero is read from offset 0. Later growth
                 * is appended. The local log is not truncated.
                 *
                 * @param [in] wire Unused. Kept so the dispatcher signature matches ServiceMonitor_Default.
                 * @param [in] commandRepeatIdx Round index of the command worker.
                 * @param [in] commandThreadIndex Thread index of the command worker.
                 * @return False when the local log path is empty, the log does not appear within 10s, or the file cannot be opened.
                 */
                bool ServiceMonitor_WSL(
                    QSharedPointer<Protocol::Wire> wire,
                    int commandRepeatIdx,
                    int commandThreadIndex);

            protected:
                QMap<QString, QString> _ExportEnvMap;

                QString _WorkingPathName;
                QString _DesignTopName;

                // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
                explicit Base(
                    const QString& srvAddr,
                    int srvPortNum,
                    EWorkType workType,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                void AddExportEnv(const QString& env, const QString& value);
                void DeleteExportEnv(const QString& env);

                virtual QString LocalLogPathFileName(int repeatIdx, int threadIndex) const = 0;
                virtual QString RemoteLogPathFileName(int repeatIdx, int threadIndex) const = 0;
                QString WorkingPathName() const;
                QString DesignTopName() const;

                QString GenCommandExport() const;
                QString GenCommandExport(const QMap<QString, QString>& exportEnvMap) const;

                QString BuildMakeRemoteShellCommand(
                    const QString& makeCommand,
                    const QString& remoteLogPathFileName,
                    const QString& leadingExportCommands = QString()) const;

                QString BuildMakeRemoteShellCommand(
                    const QString& makeCommand,
                    const QString& remoteLogPathFileName,
                    const QString& leadingExportCommands,
                    const QMap<QString, QString>& exportEnvMap) const;

                QString BuildMakeRemoteShellCommand(
                    const QString& makeCommand,
                    int repeatIdx,
                    int threadIndex,
                    const QString& leadingExportCommands = QString()) const;

                QString BuildMakeRemoteShellCommand(
                    const QString& makeCommand,
                    int repeatIdx,
                    int threadIndex,
                    const QString& leadingExportCommands,
                    const QMap<QString, QString>& exportEnvMap) const;

                virtual QSharedPointer<Protocol::Command> Command(int repeatIdx, int threadIndex) = 0;

                int GetParallelWorkerCount() const override;
                int GetRoundCount() const override;
                int GetParallelWorkerCountForRound(int roundIdx) const override;
                bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override;
                virtual void ServiceAllThreadFinished(int repeatIdx);
                void ServicePrepare() override final;
                bool Break() override final;

                virtual QStringList ServiceCommand(
                    QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex);
                // Changed: 08.12.2026 — WSL uses ServiceMonitor_WSL. Every other tool server uses ServiceMonitor_Default.
                virtual bool ServiceMonitor(
                    QSharedPointer<Protocol::Wire> wire,
                    int commandRepeatIdx,
                    int commandThreadIndex);

                virtual void PrintMonitorLogChunk(const QByteArray& chunk) = 0;
                virtual void FlushMonitorLogToConsole() = 0;

                /*!
                 * Return true when a downloaded log chunk means the remote job is done.
                 * Added: 12.09.2026
                 * Changed: 12.09.2026 — make_tc also stops on the script(1) trailer.
                 * Changed: 12.09.2026 — make_run (Regression) also stops on the script(1) trailer.
                 * Changed: 12.09.2026 — make_syn also stops on the script(1) trailer.
                 *
                 * Default is false (wait until IsServiceFinished). make_tb, make_tc,
                 * make_run, and make_syn override to stop when the script(1) trailer
                 * "Script done on" appears.
                 *
                 * @param [in] filteredChunk ANSI-filtered log bytes just written.
                 * @return true to stop the ServiceMonitor receive loop early.
                 */
                virtual bool MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const;
            };
        }
    }
};
