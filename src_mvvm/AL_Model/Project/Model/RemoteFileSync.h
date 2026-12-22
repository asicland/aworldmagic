#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/Model/Simulation/ToolServer.h>
#include <AL_Sim/Header.h>

// Changed: 22.12.2026 — GitHub Release compiles RemoteFileSync out of this header.

namespace AL_Model
{
	namespace Project
	{
		namespace Model
		{
			//! GitHub Release moc stub. The real remote file-sync model is compiled out. Added: 22.12.2026
			class RemoteFileSync : public QObject
			{
				Q_OBJECT
			};

			//! GitHub Release moc stub. The real remote file-sync worker is compiled out. Added: 22.12.2026
			class RemoteFileSyncWorker : public QObject
			{
				Q_OBJECT
			};
		}
	}
}

