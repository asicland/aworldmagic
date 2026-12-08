#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>
#include <AL_Behavior/Project/Create/Create.h>
#include <AL_Behavior/Project/Create/CreateV1.h>

namespace AL_Behavior
{
    namespace Project
    {
		

        // Changed: 04.09.2026 — Forward optional parentDir from New Project directory picker.
        QSharedPointer<AL_Interface::BehaviorProject> Factory::Create(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, EProjectVersionType eProjectVersionType, const QString& socName, const QString& parentDir)
        {
			QMutexLocker locker(MassMgr::GetInst()->Mutex());
            MassMgr::GetInst()->ClearFinishObject_QT6();

            if (!MassMgr::GetInst()->IsEmpty()) {
                return nullptr;
            }

            QSharedPointer<AL_Interface::BehaviorProject> obj;
            switch (eProjectVersionType)
            {
                case EProjectVersionType::Ver_0:
                    obj = QSharedPointer<AL_Interface::BehaviorProject>(new AL_Behavior::Project::Create::Create(prjName, vendor, version, cpuType, parentDir));
                    break;

                case EProjectVersionType::Ver_1:
                    // Changed: 25.08.2026 — CreateV1 renames template folders with socName.
                    obj = QSharedPointer<AL_Interface::BehaviorProject>(new AL_Behavior::Project::Create::CreateV1(prjName, vendor, version, cpuType, socName, parentDir));
                    break;
            }
            MassMgr::GetInst()->Add(obj);

			return obj;
        }
    }
}
