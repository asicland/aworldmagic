#pragma once

#include <AL_Behavior/Client/Make/impl/Base_impl.h>
#include <AL_Sim/Header.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace impl
            {
                class make_syn : public Base
                {
                private:
                    QString _LocalLogPathFileName;
                    QString _RemoteLogPathFileName;
                    QSharedPointer<Protocol::Command> _Command;
#if (AWM_OS == AWM_OS_LINUX)
                    //! Bytes printed to Console this run; persisted to compile.log. Added: 13.09.2026
                    QByteArray _ConsoleLogAccum;
                    //! Absolute path of synthesis/output/dcshell/compile.log. Added: 13.09.2026
                    QString _CompileLogPathFileName;

                    /*!
                     * Write _ConsoleLogAccum to compile.log (Linux: Console mirror, Break-safe).
                     * Added: 13.09.2026
                     */
                    void PersistConsoleLogToCompileLog();
#endif

                public:
                    // Changed: 15.12.2026 — Take synthesisCommand for AWM_SYNTHESIS_COMMAND export.
                    // Changed: 24.11.2026 — Take the caller's clock as dt. This constructor does not sample currentDateTime().
                    // Changed: 24.11.2026 — Take the loaded synthesis and tool-server items.
                    // A null item or a missing project tree leaves the command empty.
                    explicit make_syn(
                        const QString& srvAddr,
                        int srvPortNum,
                        const VLNV& simulVlnv,
                        QSharedPointer<AL_Sim::Config::Item::Synthesis> synthesis,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                        const QDateTime& dt,
                        const QString& synthesisCommand);

                protected:
                    QString LocalLogPathFileName(int repeatIdx, int threadIndex) const override;
                    QString RemoteLogPathFileName(int repeatIdx, int threadIndex) const override;
                    QSharedPointer<Protocol::Command> Command(int repeatIdx, int threadIndex) override;
                    void PrintMonitorLogChunk(const QByteArray& chunk) override;
                    void FlushMonitorLogToConsole() override;

                    /*!
                     * Stop log monitor when script(1) writes its done trailer.
                     * Added: 12.09.2026
                     *
                     * @param [in] filteredChunk ANSI-filtered make syn_awm log bytes.
                     * @return true if chunk contains "Script done on".
                     */
                    bool MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const override;

                    bool ServiceMonitor(
                        QSharedPointer<Protocol::Wire> wire,
                        int commandRepeatIdx,
                        int commandThreadIndex)  override final;

                    void ServiceFinished() override final;
                };

            }; // end of 'namespace impl'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
