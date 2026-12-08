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
				class DesignFiles : public Base
				{
					Q_OBJECT

				private:
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListRtlList;
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListVerilog;
					QList<QSharedPointer<AL_Sim::FileSync::Item>> _FileSyncItemListCmd;
				
				public:
					DesignFiles(QSharedPointer<Model::RemoteFileSync> remoteFileSyncModel, QObject* parent = nullptr);
					~DesignFiles();
				
				public:
					void UpdateData() override final;
					// Changed: 20.11.2026 — Returns the number of design files queued for upload.
					int Sync() override final;

					/*!
					 * Mark every inventoried design file as needing upload.
					 * Added: 20.11.2026
					 *
					 * Covers the RTL list, Verilog, and command inventories.
					 * Does not rescan the disk.
					 */
					void MarkAllNeedSync();
					
				private:
					void UpdateData_RtlList();
					void UpdateData_Verilog();
					void UpdateData_Cmd();

					QSharedPointer<AL_Sim::FileSync::Item> GetFileSyncItem(const QString& pathFileName);
				};

			} // end of 'namespace Simualtion'
		} // end of 'namespace Model'
	} // end of 'namespace Project'
} // end of 'namespace AL_Model'


