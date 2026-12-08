#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/ModelSet.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			class Loader : public QObject
			{
				Q_OBJECT

			private:
				//! Set during full Manual Reload; Design Done calls onProjectManualReloadDone when true. Added: 24.08.2026
				bool _ManualReloadChainsToProjectDone = false;

				QSharedPointer<ModelSet> _ModelSet;
				QScopedPointer<QFutureWatcher<void>> _reloadWatcherDesign;
				QScopedPointer<QFutureWatcher<void>> _reloadWatcherLibrary;
				

			public:
				explicit Loader(QSharedPointer<ModelSet> modelSet, QObject* parent);
			
			private:
				void onProjectManualReloadDone();

			signals:
				void signalProjectLibraryManualReloadRun();
				void signalProjectLibraryManualReloadDone(bool);
				void signalProjectDesignManualReloadRun();
				void signalProjectDesignManualReloadDone(bool);

			private slots:
				void slotAppAboutToQuit();
				void slotProjectManualReloadRun();
				//void slotProjectManualReloadDone();

				void slotProjectDesignManualReloadRun();
				void slotProjectDesignManualReloadDone(bool);
		
				void slotProjectLibraryManualReloadRun();
				void slotProjectLibraryManualReloadDone(bool);

				/*!
				 * After New Design Done: keep expand state; skip full Design Manual Reload.
				 * Changed: 17.09.2026 — Run moved to Provider Design; Done kept for reload.
				 * Changed: 17.09.2026 — If VLNV already in handler (UI Concurrent), no-op;
				 * otherwise SearchForIPXactFiles(VLNV) for Python disk-only create.
				 */
				void slotProjectNewDesignDone(bool bflag, VLNV const&);

				//Create Project
				// Changed: 04.09.2026 — parentDir from New Project directory field (empty = default).
				void slotProjectCreateRun(const QString& prjName, const QString& vendor, const QString& version, ECpuType cpuType, EProjectVersionType eProjectVersionType, const QString& socName, const QString& parentDir);
				// Changed: 04.09.2026 — prjPath is the absolute created project directory.
				// Changed: 11.09.2026 — socName for WriteIfMissing Origin (empty for Ver0 / Python).
				void slotProjectCreateDone(bool bFlag, const QString& prjName, const QString& vendor, const QString& version, EProjectVersionType eProjectVersionType, ECpuType cpuType, const QString& prjPath, const QString& socName);

				//Remove Project
				void slotProjectRemove(const QString& removeProject);
			};
		}
	}
}
