#pragma once

#include <AL_Behavior/Client/Make/sim/Base_sim.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			class TestBench;
			class ToolServer;
		}
	}
}

namespace AL_Behavior
{
    namespace Client
    {
        namespace Make
        {
            namespace sim
            {
                class make_tb : public Base
                {
                private:
                    QString _LocalLogPathFileName;
                    QString _RemoteLogPathFileName;
                    QSharedPointer<Protocol::Command> _Command;

                    //! Failure lines from maketb log (segfault / VCS Error-[). Added: 12.09.2026
                    int _LogErrorCount = 0;

                    /*!
                     * Count make-tb log lines that mean a non-clean VCS finish.
                     * Added: 12.09.2026
                     * Changed: 21.09.2026 — Ignore VCS cfs_ident_exec TAPI segfault lines
                     * (simv may still link); do not match vcs script line/PID numbers.
                     *
                     * @param [in] localLogPathFileName Downloaded remote maketb log.
                     * @return Number of matching failure lines (one count per line).
                     */
                    int CountLogFailures(const QString& localLogPathFileName) const;

                public:
                    // Changed: 23.11.2026 — Take the loaded tool-server item for REPO_* paths.
                    // Changed: 18.11.2026 — dt is passed to GetTBRemotePathName() and exported for tokens left in other paths.
                    // Changed: 18.11.2026 — dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm for the remote shell.
                    // Changed: 18.11.2026 — Take the clock used to expand ${AWM_DATE_*} and ${AWM_TIME_*}.
                    // Changed: 17.11.2026 — Take the shared test_bench item for the shell and log paths.
                    /*!
                     * Build the remote make-testbench client.
                     * Changed: 16.11.2026 — Take the remote shell path and send "source <path>".
                     *
                     * A null testBench leaves the command unset and the log paths empty.
                     * dt replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm} in the bench directory
                     * and is exported so the remote shell can expand tokens left in other paths.
                     * ${AWM_TEST_BENCH} stays in the bench path.
                     *
                     * @param [in] srvAddr Remote agent address.
                     * @param [in] srvPortNum Remote agent port.
                     * @param [in] simulVlnv Simulation design VLNV.
                     * @param [in] testBench Shared test_bench item. May be null.
                     * @param [in] toolServer Shared tool-server item. May be null.
                     * @param [in] dt Clock exported as AWM_DATE_MMDD and AWM_TIME_HHmm.
                     */
                    explicit make_tb(
                        const QString& srvAddr,
                        int srvPortNum,
                        const VLNV& simulVlnv,
                        QSharedPointer<AL_Sim::Config::Item::TestBench> testBench,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                        const QDateTime& dt);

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
                     * @param [in] filteredChunk ANSI-filtered maketb log bytes.
                     * @return true if chunk contains "Script done on".
                     */
                    bool MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const override;

                    bool ServiceMonitor(
                        QSharedPointer<Protocol::Wire> wire,
                        int commandRepeatIdx,
                        int commandThreadIndex)  override final;

                    void ServiceFinished() override final;
                };

            }; // end of 'namespace sim'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
