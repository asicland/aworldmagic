#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/ModelSet.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			class Base : public QObject
			{
				Q_OBJECT

			private:
				QSharedPointer<ModelSet> _ModelSet;
					
			public:
				explicit Base(QSharedPointer<ModelSet> modelSet, QObject* parent);

			protected:
				// Changed: 20.11.2026 — Returns the number of AWM files queued for upload.
				int Sync_AwmFiles();

				/*!
				 * Save dirty awm editors whose file names match extFilter, then queue only those awm files.
				 * Added: 19.11.2026
				 *
				 * extFilter is a semicolon-separated QDir name filter, for example
				 * "Makefile;*.sh;*.py;*.f". An empty filter queues nothing.
				 * The no-argument Sync_AwmFiles() still queues the full awm inventory.
				 *
				 * @param [in] extFilter Semicolon-separated file-name filters.
				 */
				void Sync_AwmFiles(const QString& extFilter);
				// Changed: 20.11.2026 — Returns the number of tool files queued for upload.
				int Sync_ToolFiles();
				// Changed: 20.11.2026 — Returns the number of design files queued for upload.
				int Sync_DesignFiles();

				// Changed: 14.12.2026 — Moved from Synthesis::Base so Simulation FileSync can queue impl files.
				// Changed: 23.11.2026 — Returns the number of implementation files queued for upload.
				/*!
				 * Save dirty impl editors and queue implementation files that need sync.
				 * Added: 14.12.2026
				 *
				 * @return Number of implementation files queued for upload.
				 */
				int Sync_ImplFiles();

				/*!
				 * Save dirty flow editors and queue flow files that need sync.
				 * Added: 14.12.2026
				 *
				 * @return Number of flow files queued for upload.
				 */
				int Sync_FlowFiles();

				QSharedPointer<Project::ModelSet> GetModelSet();
			};

		} // end of 'namespace Provider'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'
