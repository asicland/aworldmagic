#pragma once

namespace AL_Sim
{
	namespace FileSync
	{
		// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
		class AL_SIM_EXPORT Item
		{
		private:
			QString _LocalPathFileName;
			QString _RemotePathFileName;

			// Changed: 20.11.2026 — Per-item atomic so Saved(), Uploaded(), and IsNeedSync()
			// publish the same flag across the file-watcher thread and RemoteFileSyncWorker.
			std::atomic<bool> _IsNeedSync;
			//! When true, the next upload ignores the remote hash cache. Added: 20.11.2026
			std::atomic<bool> _SkipHashCache;
			QDateTime _ModifyTimeLast;
			bool _IsPrintLog;
			EWorkType _eWorkType;

		public:
			// Changed: 20.11.2026 — Moved from AL_Model::Project::Model::FileSyncItem.
			Item(EWorkType eWorkType, const QString& localPathFileName, bool isPrintLog = true);

			bool IsThisLocalPathFileName(const QString& localPathFileName);
			bool IsNeedSync();

			const QString& GetLocalPathFileName();
			const QString& GetRemotePathFileName();
			EWorkType GetWorkType();
			bool IsPrintLog();

			void Saved();
			void Uploaded();

			/*!
			 * Remember that the next upload must ignore the remote hash cache.
			 * Added: 20.11.2026
			 *
			 * Force Sync sets this. Saved() does not. Uploaded() clears it.
			 *
			 * @param [in] skip True to upload even when the cached hash matches.
			 */
			void SetSkipHashCache(bool skip);

			/*!
			 * True when the next upload must ignore the remote hash cache.
			 * Added: 20.11.2026
			 *
			 * @return True for a file marked by Force Sync and not yet uploaded.
			 */
			bool SkipHashCache();
		};

	}
}
