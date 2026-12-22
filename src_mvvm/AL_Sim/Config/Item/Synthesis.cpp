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
			// Changed: 14.12.2026 — Also store awm_gen_file_path, awm_gen_file_sdc_list,
			// and awm_gen_file_verilog_list. List local and remote paths are after #{...}.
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
				const QString& awmLogRemotePathFileName,
				const QString& awmGenFilePathContext,
				const QString& awmGenFilePathLocal,
				const QString& awmGenFilePathRemote,
				const QString& awmGenFileSdcListContext,
				const QString& awmGenFileSdcListLocal,
				const QString& awmGenFileSdcListRemote,
				const QString& awmGenFileVerilogListContext,
				const QString& awmGenFileVerilogListLocal,
				const QString& awmGenFileVerilogListRemote)
				: _ShContext(shContext)
				, _ShLocalPathFileName(shLocalPathFileName)
				, _ShRemotePathFileName(shRemotePathFileName)
				, _AwmLogContext(awmLogContext)
				, _AwmLogLocalPathFileName(awmLogLocalPathFileName)
				, _AwmLogRemotePathFileName(awmLogRemotePathFileName)
				, _AwmGenFilePathContext(awmGenFilePathContext)
				, _AwmGenFilePathLocal(awmGenFilePathLocal)
				, _AwmGenFilePathRemote(awmGenFilePathRemote)
				, _AwmGenFileSdcListContext(awmGenFileSdcListContext)
				, _AwmGenFileSdcListLocalPathFileName(awmGenFileSdcListLocal)
				, _AwmGenFileSdcListRemotePathFileName(awmGenFileSdcListRemote)
				, _AwmGenFileVerilogListContext(awmGenFileVerilogListContext)
				, _AwmGenFileVerilogListLocalPathFileName(awmGenFileVerilogListLocal)
				, _AwmGenFileVerilogListRemotePathFileName(awmGenFileVerilogListRemote)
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

			//-----
			// Function: Synthesis::GetAwmGenFilePathContext()
			// Date: 14.12.2026
			// Returns the raw synthesis.awm_gen_file_path value. ${REPO_*} stays.
			//-----
			QString Synthesis::GetAwmGenFilePathContext() const
			{
				return _AwmGenFilePathContext;
			}

			//-----
			// Function: Synthesis::GetAwmGenFilePathLocal()
			// Date: 14.12.2026
			// Returns the local generated-file directory.
			//-----
			QString Synthesis::GetAwmGenFilePathLocal() const
			{
				return _AwmGenFilePathLocal;
			}

			//-----
			// Function: Synthesis::GetAwmGenFilePathRemote()
			// Date: 14.12.2026
			// Returns the remote generated-file directory. Linux returns the local directory.
			//-----
			QString Synthesis::GetAwmGenFilePathRemote() const
			{
				return Local::RemoteOrLocal(_AwmGenFilePathLocal, _AwmGenFilePathRemote);
			}

			//-----
			// Function: Synthesis::GetAwmGenFileSdcListContext()
			// Date: 14.12.2026
			// Returns the raw synthesis.awm_gen_file_sdc_list value. #{...} stays.
			//-----
			QString Synthesis::GetAwmGenFileSdcListContext() const
			{
				return _AwmGenFileSdcListContext;
			}

			//-----
			// Function: Synthesis::GetAwmGenFileSdcListLocalPathFileName()
			// Date: 14.12.2026
			// Returns the local SDC file-list path after #{...} expansion.
			//-----
			QString Synthesis::GetAwmGenFileSdcListLocalPathFileName() const
			{
				return _AwmGenFileSdcListLocalPathFileName;
			}

			//-----
			// Function: Synthesis::GetAwmGenFileSdcListRemotePathFileName()
			// Date: 14.12.2026
			// Returns the remote SDC file-list path. Linux returns the local path.
			//-----
			QString Synthesis::GetAwmGenFileSdcListRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_AwmGenFileSdcListLocalPathFileName, _AwmGenFileSdcListRemotePathFileName);
			}

			//-----
			// Function: Synthesis::GetAwmGenFileVerilogListContext()
			// Date: 14.12.2026
			// Returns the raw synthesis.awm_gen_file_verilog_list value. #{...} stays.
			//-----
			QString Synthesis::GetAwmGenFileVerilogListContext() const
			{
				return _AwmGenFileVerilogListContext;
			}

			//-----
			// Function: Synthesis::GetAwmGenFileVerilogListLocalPathFileName()
			// Date: 14.12.2026
			// Returns the local Verilog file-list path after #{...} expansion.
			//-----
			QString Synthesis::GetAwmGenFileVerilogListLocalPathFileName() const
			{
				return _AwmGenFileVerilogListLocalPathFileName;
			}

			//-----
			// Function: Synthesis::GetAwmGenFileVerilogListRemotePathFileName()
			// Date: 14.12.2026
			// Returns the remote Verilog file-list path. Linux returns the local path.
			//-----
			QString Synthesis::GetAwmGenFileVerilogListRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_AwmGenFileVerilogListLocalPathFileName, _AwmGenFileVerilogListRemotePathFileName);
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
