#include <AL_Behavior/BuildOptions.h>
#include <AL_Behavior/Factory.h>

namespace AL_Behavior
{
	static MassMgr* _Inst = NULL;

	void MassMgr::CreateInst() {
		_Inst = new MassMgr();
	}

	MassMgr* MassMgr::GetInst() {
		return _Inst;
	}

	QMutex* MassMgr::Mutex() {
		return &_CreateMassMutex;
	}

	//only qt6,  more complicated
	void MassMgr::ClearFinishObject_QT6()
	{
		QMutexLocker locker(&_InternalSyncMutex);

		auto& list = _BehaviorMassList;
		list.erase(std::remove_if(list.begin(), list.end(),
			[](const QSharedPointer<AL_Interface::BehaviorMass>& b) {
				return b->IsFinish();
			}), list.end());
	}

	void MassMgr::Add(QSharedPointer<AL_Interface::BehaviorMass> obj) {

		QMutexLocker locker(&_InternalSyncMutex);

		_BehaviorMassList.append(obj);
	}

	bool MassMgr::IsEmpty() {

		QMutexLocker locker(&_InternalSyncMutex);

		return (_BehaviorMassList.count() == 0);
	}

	bool MassMgr::BreakAll()
	{
		QMutexLocker locker(&_InternalSyncMutex);

		for (auto b : _BehaviorMassList) {
			if (!b->IsFinish()) {
				b->Break();
			}
		}

		return true;
	}
		
} // end of 'namespace AL_Behavior'



