#include <AL_Behavior/BuildOptions.h>
#include <AL_Comm/AwmConst.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_Behavior/Client/SyncProject.h>

namespace AL_Behavior
{
    namespace Client
    {
        //-----
        // Function: SyncProject::SyncProject()
        // Changed: 30.11.2026 — Forward the loaded tool-server item to Client::Base.
        //-----
        SyncProject::SyncProject(
            const QString& srvAddr,
            int srvPortNum,
            const QString& prjPath,
            QSharedPointer<QAbstractItemModel> tcSourceModel,
            QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer)
            : Base(EWorkType::Simulation_SyncRemoteProject, srvAddr, srvPortNum, toolServer)
            , _PrjPath(prjPath)
            , _TcSourceModel(tcSourceModel)
        {
            Q_ASSERT(tcSourceModel != nullptr);
        }

        int SyncProject::GetParallelWorkerCountForRound(int roundIdx) const
        {
            Q_UNUSED(roundIdx);
            return GetParallelWorkerCount();
        }

        bool SyncProject::ServiceOneThread(QSharedPointer<Protocol::Wire> wire, int repeatIdx, int threadIndex)
        {
            int rows = _TcSourceModel->rowCount();
            for (int r = 0; r < rows; ++r)
            {
                QModelIndex idx = _TcSourceModel->index(r, 0);
                QString text = _TcSourceModel->data(idx, Qt::DisplayRole).toString();
                ALOGD(text);
            }

            return true;
        }

    } // end of 'namespace Client'

} // end of 'namespace AL_Behavior'





