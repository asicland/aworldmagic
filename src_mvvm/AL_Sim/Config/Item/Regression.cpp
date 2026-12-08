#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Item/Regression.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::RemoteOrLocal()
		// Date: 18.11.2026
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
			// Function: Regression::Regression()
			// Date: 18.11.2026
			// Stores the raw context plus local and remote paths for
			// regression.sh_path_file and regression.awm_log_path_file.
			//-----
			Regression::Regression(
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
			// Function: Regression::GetShContext()
			// Date: 18.11.2026
			// Returns the raw regression.sh_path_file value. ${REPO_*} stays.
			//-----
			QString Regression::GetShContext() const
			{
				return _ShContext;
			}

			//-----
			// Function: Regression::GetShLocalPathFileName()
			// Date: 18.11.2026
			// Returns the local regression script path.
			//-----
			QString Regression::GetShLocalPathFileName() const
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: Regression::GetShRemotePathFileName()
			// Date: 18.11.2026
			// Returns the remote regression script path. Linux returns the local path.
			//-----
			QString Regression::GetShRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_ShLocalPathFileName, _ShRemotePathFileName);
			}

			//-----
			// Function: Regression::StoredShLocalPathFileName()
			// Date: 18.11.2026
			// Returns the stored local script path so the JSON loader can replace it.
			//-----
			QString& Regression::StoredShLocalPathFileName()
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: Regression::GetAwmLogContext()
			// Date: 18.11.2026
			// Returns the raw regression.awm_log_path_file value. ${REPO_*} stays.
			//-----
			QString Regression::GetAwmLogContext() const
			{
				return _AwmLogContext;
			}

			//-----
			// Function: Regression::GetAwmLogLocalPathFileName()
			// Date: 18.11.2026
			// Returns the local regression log file path.
			//-----
			QString Regression::GetAwmLogLocalPathFileName() const
			{
				return _AwmLogLocalPathFileName;
			}

			//-----
			// Function: Regression::GetAwmLogRemotePathFileName()
			// Date: 18.11.2026
			// Returns the remote regression log file path. Linux returns the local path.
			//-----
			QString Regression::GetAwmLogRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_AwmLogLocalPathFileName, _AwmLogRemotePathFileName);
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
