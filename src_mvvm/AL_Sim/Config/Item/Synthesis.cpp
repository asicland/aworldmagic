#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Item/Synthesis.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::RemoteOrLocal()
		// Date: 24.11.2026
		// Windows returns the remote string. Linux returns the local string.
		//-----
		QString RemoteOrLocal(const QString& localPath, const QString& remotePath)
		{
#if (AWM_OS == AWM_OS_WIN)
			Q_UNUSED(localPath);
			return remotePath;
#else
			Q_UNUSED(remotePath);
			return localPath;
#endif
		}
	}
}

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			//-----
			// Function: Synthesis::Synthesis()
			// Date: 24.11.2026
			// Stores the raw context plus local and remote paths for
			// synthesis.sh_path_file and synthesis.awm_log_path_file.
			//-----
			Synthesis::Synthesis(
				const QString& shContext,
				const QString& shLocalPathFileName,
				const QString& shRemotePathFileName,
				const QString& awmLogContext,
				const QString& awmLogLocalPathFileName,
				const QString& awmLogRemotePathFileName)
				: _ShContext(shContext)
				, _ShLocalPathFileName(shLocalPathFileName)
				, _ShRemotePathFileName(shRemotePathFileName)
				, _AwmLogContext(awmLogContext)
				, _AwmLogLocalPathFileName(awmLogLocalPathFileName)
				, _AwmLogRemotePathFileName(awmLogRemotePathFileName)
			{
			}

			//-----
			// Function: Synthesis::GetShContext()
			// Date: 24.11.2026
			// Returns the raw synthesis.sh_path_file value. ${REPO_*} stays.
			//-----
			QString Synthesis::GetShContext() const
			{
				return _ShContext;
			}

			//-----
			// Function: Synthesis::GetShLocalPathFileName()
			// Date: 24.11.2026
			// Returns the local synthesis script path.
			//-----
			QString Synthesis::GetShLocalPathFileName() const
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: Synthesis::GetShRemotePathFileName()
			// Date: 24.11.2026
			// Returns the remote synthesis script path. Linux returns the local path.
			//-----
			QString Synthesis::GetShRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_ShLocalPathFileName, _ShRemotePathFileName);
			}

			//-----
			// Function: Synthesis::StoredShLocalPathFileName()
			// Date: 24.11.2026
			// Returns the stored local script path so the JSON loader can replace it.
			//-----
			QString& Synthesis::StoredShLocalPathFileName()
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: Synthesis::GetAwmLogContext()
			// Date: 24.11.2026
			// Returns the raw synthesis.awm_log_path_file value. ${REPO_*} stays.
			//-----
			QString Synthesis::GetAwmLogContext() const
			{
				return _AwmLogContext;
			}

			//-----
			// Function: Synthesis::GetAwmLogLocalPathFileName()
			// Date: 24.11.2026
			// Returns the local synthesis log file path.
			//-----
			QString Synthesis::GetAwmLogLocalPathFileName() const
			{
				return _AwmLogLocalPathFileName;
			}

			//-----
			// Function: Synthesis::GetAwmLogRemotePathFileName()
			// Date: 24.11.2026
			// Returns the remote synthesis log file path. Linux returns the local path.
			//-----
			QString Synthesis::GetAwmLogRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_AwmLogLocalPathFileName, _AwmLogRemotePathFileName);
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
