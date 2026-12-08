#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>

#include <AL_Model/Project/Model/RemoteFileSync.h>
#include <AL_Sim/Header.h>

#include "Base_prjv1.h"

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			namespace ProjectV1
			{
				class ImplFiles : public Base
				{
					Q_OBJECT

				private:
					QSharedPointer<AL_Sim::FileSync::Item> _FileSyncItemMakefile;
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListSDC;
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListTCL;
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListSGDC;
				
				public:
					ImplFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent = nullptr);
					~ImplFiles();
				
				public:
					void UpdateData() override final;
					// Changed: 20.11.2026 — Returns the number of implementation files queued for upload.
					int Sync() override final;

					/*!
					 * Mark every inventoried implementation file so the next Sync() uploads it.
					 * Added: 23.11.2026
					 *
					 * Covers the impl Makefile and the SDC, TCL, and SGDC lists. Does not rescan
					 * the disk. Force Sync Files uses this so the upload ignores the hash cache.
					 */
					void MarkAllNeedSync();
					
				private:
					void UpdateData_Makefile();

					void UpdateData_SDC();
					void UpdateData_TCL();
					void UpdateData_SGDC();
					QSharedPointer<AL_Sim::FileSync::Item> GetFileSyncItem(const QString& pathFileName);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'


