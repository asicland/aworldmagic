#include <AL_Sim/BuildOptions.h>
#include <AL_Comm/Props/AwmProperties.h>
#include <AL_Sim/FileSync/Item/Item.h>

namespace AL_Sim
{
	namespace FileSync
	{
		//-----
		// Function: Item::Item()
		// Changed: 20.11.2026 — The force-upload flag starts false so a normal sync uses the hash cache.
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		Item::Item(EWorkType eWorkType,
			const QString& localPathFileName,
			bool isPrintLog
		) :
			_LocalPathFileName(localPathFileName)
			, _RemotePathFileName(AwmProperties::Inst()->ConvertLocalProjectPathFileNameToRemoteProjectPathFileName(localPathFileName))
			, _IsNeedSync(true)
			, _SkipHashCache(false)
			, _eWorkType(eWorkType)
			, _IsPrintLog(isPrintLog)
		{

		}

		//-----
		// Function: Item::GetLocalPathFileName()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		const QString& Item::GetLocalPathFileName()
		{
			return _LocalPathFileName;
		}

		//-----
		// Function: Item::GetRemotePathFileName()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		const QString& Item::GetRemotePathFileName()
		{
			return _RemotePathFileName;
		}

		//-----
		// Function: Item::GetWorkType()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		EWorkType Item::GetWorkType()
		{
			return _eWorkType;
		}

		//-----
		// Function: Item::IsPrintLog()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		bool Item::IsPrintLog()
		{
			return _IsPrintLog;
		}

		//-----
		// Function: Item::IsNeedSync()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		// Changed: 20.11.2026 — Acquire-load the per-item flag so a reader sees a store
		// from Saved() or Uploaded() on another thread.
		//-----
		bool Item::IsNeedSync()
		{
			return _IsNeedSync.load(std::memory_order_acquire);
		}

		//-----
		// Function: Item::IsThisLocalPathFileName()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		//-----
		bool Item::IsThisLocalPathFileName(const QString& localPathFileName)
		{
			return _LocalPathFileName.compare(localPathFileName, Qt::CaseInsensitive) == 0;
		}

		//-----
		// Function: Item::Saved()
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		// Changed: 20.11.2026 — Release-store true on the per-item flag. The shared static
		// mutex only serialized writers and left IsNeedSync() unsynchronized.
		//-----
		void Item::Saved()
		{
			_IsNeedSync.store(true, std::memory_order_release);
		}

		//-----
		// Function: Item::Uploaded()
		// Changed: 20.11.2026 — Also clear the force-upload flag so the next sync uses the hash cache.
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		// Changed: 20.11.2026 — Release-store false on the per-item flag. The shared static
		// mutex only serialized writers and left IsNeedSync() unsynchronized.
		//-----
		void Item::Uploaded()
		{
			_IsNeedSync.store(false, std::memory_order_release);
			// Changed: 20.11.2026 — A finished upload returns to the hash-cache path.
			_SkipHashCache.store(false, std::memory_order_release);
		}

		//-----
		// Function: Item::SetSkipHashCache()
		// Date: 20.11.2026
		// Force Sync sets this so the next upload ignores the remote hash cache.
		//-----
		void Item::SetSkipHashCache(bool skip)
		{
			_SkipHashCache.store(skip, std::memory_order_release);
		}

		//-----
		// Function: Item::SkipHashCache()
		// Date: 20.11.2026
		// Acquire-load the force-upload flag for the upload worker.
		//-----
		bool Item::SkipHashCache()
		{
			return _SkipHashCache.load(std::memory_order_acquire);
		}

	}
}
