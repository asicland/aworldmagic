#pragma once

#include <AL_Behavior/Client/Base.h>
#include <AL_Comm/VLNV.h>

#include <AL_Behavior/Client/Protocol/Command.h>
#include <AL_Behavior/Client/Protocol/FileDownloader.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Simulation
        {
            namespace Cadence_irun
            {

                class TestCaseRegression : public Base
                {
                private:
                    enum class EResult
                    {
                        None,
                        Regression_Pass,
                        Regression_Fail,
                        Download_Fail,
                    };
                private:
                    QStringList _TcNameList;
                    bool _covEnable;
                    QString _tbName;
                    VLNV _designVlnv;
                    QString _platformName;
            
                    QVector<QSharedPointer<Protocol::Command>> _CommandVecotr;
                    QVector<QSharedPointer<Protocol::FileDownloader>> _FileDownloaderLogVector;
                    QVector<bool> _IsServiceRunVector;
                    QVector<bool> _IsServiceDoneVector;
                    QVector<EResult> _Result;
                    int _ServiceDoneCount;

                    int _ParallelWorkerCount;
                    int _RoundCount;

                public:
                    // Changed: 30.11.2026 — Take the loaded tool-server item.
                    explicit TestCaseRegression(
                        const QString& srvAddr,
                        int srvPortNum,
                        const QStringList& tcNameList,
                        const VLNV& designVlnv,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
                    // Changed: 30.11.2026 — Take the loaded tool-server item.
                    explicit TestCaseRegression(
                        const QString& srvAddr,
                        int srvPortNum,
                        const QStringList& tcNameList,
                        bool covEnable,
                        const QString& tbName,
                        const VLNV& designVlnv,
                        QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                    bool Break() override final;

                protected:
                    int GetParallelWorkerCount() const override final;
                    int GetRoundCount() const override final;
                    int GetParallelWorkerCountForRound(int roundIdx) const override final;

                    bool ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex) override final;
                    //void ServiceAllThreadFinished(int repeatIdx) override final;
                    void ServicePrepare() override final;
                    void ServiceFinished() override final;

                    bool Monitor() override final;
                    bool IsNeedMonitor() override final;

                private:
                    QString testCaseNC(const QString& tcName) const;
                    QStringList readLogLinesRun(const QString& localLogPath) const;
                    bool IsPass(const QString& localLogPath) const;

                    bool GenerateProtocol(QString tcName, /*OUT*/QSharedPointer<Protocol::Command>& irunCommand, /*OUT*/QSharedPointer<Protocol::FileDownloader>& fileDownloaderLog);
                };
    
            };  // end of 'namespace Cadence_irun'
        }; // end of 'namespace Simulation'
    }; // end of 'namespace Client'
}; // end of 'namespace AL_Behavior'