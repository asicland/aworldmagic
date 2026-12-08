#pragma once

#include <AL_Behavior/Client/Make/sim/Base_sim.h>

namespace AL_Sim
{
    namespace Config
    {
        namespace Item
        {
            class TestCase;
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
                class make_tc : public Base
                {
                private:
                    QList<QString> _LocalLogPathFileNameList;
                    QList<QString> _RemoteLogPathFileNameList;
                    QList<QSharedPointer<Protocol::Command>> _CommandList;

                    QStringList _TcNameList;
                    int _TcSlotCount = 0;
                    int _RoundCount = 0;
                    int  _TotoalErrorCount = 0;

                public:
                    // Changed: 23.11.2026 — Take the loaded tool-server item for output and REPO_* paths.
                    // Changed: 18.11.2026 — dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm for the remote shell.
                    // Changed: 18.11.2026 — Take the clock used to expand ${AWM_DATE_*} and ${AWM_TIME_*}.
                    // Changed: 17.11.2026 — Take the shared test_case item for the shell and log paths.
                    /*!
                     * Build the remote testcase-build client.
                     * Changed: 17.11.2026 — Take the shared test_case item. A null item
                     * leaves the command list empty.
                     *
                     * Each test-case name gets one source command and one local/remote log path.
                     * dt is exported as AWM_DATE_MMDD and AWM_TIME_HHmm. Getters leave those tokens.
                     *
                     * @param [in] srvAddr Remote agent address.
                     * @param [in] srvPortNum Remote agent port.
                     * @param [in] simulVlnv Simulation design VLNV.
                     * @param [in] tcNameList Test-case names to build.
                     * @param [in] testCase Shared test_case item. May be null.
                     * @param [in] toolServer Shared tool-server item. May be null.
                     * @param [in] dt Clock exported as AWM_DATE_MMDD and AWM_TIME_HHmm.
                     */
                    explicit make_tc(
                        const QString& srvAddr,
                        int srvPortNum,
                        const VLNV& simulVlnv,
                        const QStringList& tcNameList,
                        QSharedPointer<AL_Sim::Config::Item::TestCase> testCase,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer,
                        const QDateTime& dt);

                protected:
                    int GetParallelWorkerCount() const override;
                    int GetRoundCount() const override;
                    int GetParallelWorkerCountForRound(int roundIdx) const override;

                    QString LocalLogPathFileName(int repeatIdx, int threadIndex) const override;
                    QString RemoteLogPathFileName(int repeatIdx, int threadIndex) const override;
                    QSharedPointer<Protocol::Command> Command(int repeatIdx, int threadIndex) override;
                    bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override;
                    void ServiceAllThreadFinished(int repeatIdx) override final;
                    void ServiceFinished() override final;

                protected:
                    void PrintMonitorLogChunk(const QByteArray& chunk) override;
                    void FlushMonitorLogToConsole() override;

                    /*!
                     * Stop log monitor when script(1) writes its done trailer.
                     * Added: 12.09.2026
                     *
                     * @param [in] filteredChunk ANSI-filtered maketc log bytes.
                     * @return true if chunk contains "Script done on".
                     */
                    bool MonitorLogIndicatesFinished(const QByteArray& filteredChunk) const override;

                private:
                    bool IsMonitorThread(int threadIndex) const;
                    int CommandIndex(int repeatIdx, int threadIndex) const;
                    void ParsingResult(const QStringList& resultList);
                    QString TcName(int repeatIdx, int threadIndex) const;
                };

            }; // end of 'namespace sim'
        }; // end of 'namespace Make'
    };// end of 'namespace Client'
}; // end of 'namespace AL_Behavior'
