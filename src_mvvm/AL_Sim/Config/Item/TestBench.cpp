#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Item/TestBench.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: Local::ReplaceDateTimeTokens()
		// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss} before ${AWM_TIME_HHmm}.
		// ss is the two-digit second. The shorter token is a prefix of the longer one.
		// Changed: 18.11.2026 — Also replace ${AWM_DESIGN_TOP}. An invalid clock
		// still replaces the design name and leaves the date and time tokens.
		// Date: 18.11.2026
		// Replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm}. ${AWM_TEST_BENCH} stays.
		// An invalid clock or an empty string leaves the text unchanged.
		//-----
		QString ReplaceDateTimeTokens(const QString& text, const QString& designTopName, const QDateTime& dt)
		{
			if (text.isEmpty())
			{
				return text;
			}

			// Path with the design name applied. Date and time wait for a valid clock. Added: 18.11.2026
			QString result = text;
			result.replace(QStringLiteral("${AWM_DESIGN_TOP}"), designTopName);
			if (!dt.isValid())
			{
				return result;
			}

			result.replace(QStringLiteral("${AWM_DATE_MMDD}"), dt.toString(QStringLiteral("MMdd")));
			// Changed: 19.11.2026 — Six-digit ${AWM_TIME_HHmmss} before four-digit ${AWM_TIME_HHmm}.
			// Replacing the shorter token first would leave a trailing "ss}" in the name.
			result.replace(QStringLiteral("${AWM_TIME_HHmmss}"), dt.toString(QStringLiteral("HHmmss")));
			result.replace(QStringLiteral("${AWM_TIME_HHmm}"), dt.toString(QStringLiteral("HHmm")));
			return result;
		}

		//-----
		// Function: Local::JoinPathAndName()
		// Date: 18.11.2026
		// Joins a directory and a name. Empty when either part is empty.
		//-----
		QString JoinPathAndName(const QString& path, const QString& name)
		{
			if (path.isEmpty() || name.isEmpty())
			{
				return QString();
			}

			return QDir::cleanPath(path + QStringLiteral("/") + name);
		}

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
			// Function: TestBench::TestBench()
			// Changed: 18.11.2026 — Store raw context plus local and remote paths for
			// sh_path_file, awm_log_path_file, tb_path, tb_name, sim_rtl_flist_path,
			// and sim_rtl_flist_name.
			// Changed: 18.11.2026 — Also store local and remote test_bench sim_rtl.f paths.
			// Changed: 18.11.2026 — Also store local and remote test_bench.path directories.
			// Changed: 17.11.2026 — Store log_path directories and one bare log_file_name.
			// Changed: 17.11.2026 — Also store local and remote test_bench.log_file paths.
			// Date: 16.11.2026
			// Stores the local and remote make-testbench script paths.
			//-----
			TestBench::TestBench(
				const QString& shContext,
				const QString& shLocalPathFileName,
				const QString& shRemotePathFileName,
				const QString& awmLogContext,
				const QString& awmLogLocalPathFileName,
				const QString& awmLogRemotePathFileName,
				const QString& tbPathContext,
				const QString& tbPathLocal,
				const QString& tbPathRemote,
				const QString& tbNameContext,
				const QString& simRtlFileListPathContext,
				const QString& simRtlFileListPathLocal,
				const QString& simRtlFileListPathRemote,
				const QString& simRtlFileListNameContext)
				: _ShContext(shContext)
				, _ShLocalPathFileName(shLocalPathFileName)
				, _ShRemotePathFileName(shRemotePathFileName)
				, _AwmLogContext(awmLogContext)
				, _AwmLogLocalPathFileName(awmLogLocalPathFileName)
				, _AwmLogRemotePathFileName(awmLogRemotePathFileName)
				, _TBPathContext(tbPathContext)
				, _TBPathLocal(tbPathLocal)
				, _TBPathRemote(tbPathRemote)
				, _TBNameContext(tbNameContext)
				, _SimRtlFileListPathContext(simRtlFileListPathContext)
				, _SimRtlFileListPathLocal(simRtlFileListPathLocal)
				, _SimRtlFileListPathRemote(simRtlFileListPathRemote)
				, _SimRtlFileListNameContext(simRtlFileListNameContext)
			{
			}

			//-----
			// Function: TestBench::GetShContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.sh_path_file value. ${REPO_*} stays.
			//-----
			QString TestBench::GetShContext() const
			{
				return _ShContext;
			}

			//-----
			// Function: TestBench::GetShLocalPathFileName()
			// Date: 18.11.2026
			// Returns the local make-testbench script path.
			//-----
			QString TestBench::GetShLocalPathFileName() const
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: TestBench::GetShRemotePathFileName()
			// Date: 18.11.2026
			// Returns the remote make-testbench script path. Linux returns the local path.
			//-----
			QString TestBench::GetShRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_ShLocalPathFileName, _ShRemotePathFileName);
			}

			//-----
			// Function: TestBench::StoredShLocalPathFileName()
			// Date: 18.11.2026
			// Returns the stored local script path so the JSON loader can replace it.
			//-----
			QString& TestBench::StoredShLocalPathFileName()
			{
				return _ShLocalPathFileName;
			}

			//-----
			// Function: TestBench::GetAwmLogContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.awm_log_path_file value. ${REPO_*} stays.
			//-----
			QString TestBench::GetAwmLogContext() const
			{
				return _AwmLogContext;
			}

			//-----
			// Function: TestBench::GetAwmLogLocalPathFileName()
			// Date: 18.11.2026
			// Returns the local make-testbench log file path.
			//-----
			QString TestBench::GetAwmLogLocalPathFileName() const
			{
				return _AwmLogLocalPathFileName;
			}

			//-----
			// Function: TestBench::GetAwmLogRemotePathFileName()
			// Date: 18.11.2026
			// Returns the remote make-testbench log file path. Linux returns the local path.
			//-----
			QString TestBench::GetAwmLogRemotePathFileName() const
			{
				return Local::RemoteOrLocal(_AwmLogLocalPathFileName, _AwmLogRemotePathFileName);
			}

			//-----
			// Function: TestBench::GetTBPathContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.tb_path value. ${REPO_*} stays.
			//-----
			QString TestBench::GetTBPathContext() const
			{
				return _TBPathContext;
			}

			//-----
			// Function: TestBench::GetTBNameContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.tb_name value. Date, time, and test-bench tokens stay.
			//-----
			QString TestBench::GetTBNameContext() const
			{
				return _TBNameContext;
			}

			//-----
			// Function: TestBench::GetTBRemotePath()
			// Date: 19.11.2026
			// Returns the resolved test_bench.tb_path directory. Linux returns the local directory.
			// tb_name is not appended.
			//-----
			QString TestBench::GetTBRemotePath() const
			{
				return Local::RemoteOrLocal(_TBPathLocal, _TBPathRemote);
			}

			//-----
			// Function: TestBench::GetTBName()
			// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — Replace ${AWM_DESIGN_TOP} with designTopName.
			// Date: 18.11.2026
			// Replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm}. ${AWM_TEST_BENCH} stays.
			//-----
			QString TestBench::GetTBName(const QString& designTopName, const QDateTime& dt) const
			{
				return Local::ReplaceDateTimeTokens(_TBNameContext, designTopName, dt);
			}

			//-----
			// Function: TestBench::GetTBLocalPathName()
			// Changed: 19.11.2026 — GetTBName also replaces ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — Pass designTopName into GetTBName().
			// Date: 18.11.2026
			// Joins the local tb_path directory and the clock-expanded tb_name.
			// Empty when either part is empty. ${AWM_TEST_BENCH} stays.
			//-----
			QString TestBench::GetTBLocalPathName(const QString& designTopName, const QDateTime& dt) const
			{
				return Local::JoinPathAndName(_TBPathLocal, GetTBName(designTopName, dt));
			}

			//-----
			// Function: TestBench::GetTBRemotePathName()
			// Changed: 19.11.2026 — GetTBName also replaces ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — Pass designTopName into GetTBName().
			// Date: 18.11.2026
			// Joins the remote tb_path directory and the clock-expanded tb_name.
			// Linux uses the local directory. Empty when either part is empty.
			//-----
			QString TestBench::GetTBRemotePathName(const QString& designTopName, const QDateTime& dt) const
			{
				const QString tbPath = Local::RemoteOrLocal(_TBPathLocal, _TBPathRemote);
				return Local::JoinPathAndName(tbPath, GetTBName(designTopName, dt));
			}

			//-----
			// Function: TestBench::GetSimRtlFileListPathContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.sim_rtl_flist_path value. #{...} stays.
			//-----
			QString TestBench::GetSimRtlFileListPathContext() const
			{
				return _SimRtlFileListPathContext;
			}

			//-----
			// Function: TestBench::GetSimRtlFileListNameContext()
			// Date: 18.11.2026
			// Returns the raw test_bench.sim_rtl_flist_name value.
			//-----
			QString TestBench::GetSimRtlFileListNameContext() const
			{
				return _SimRtlFileListNameContext;
			}

			//-----
			// Function: TestBench::GetSimRtlFileListLocalPathFileName()
			// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — Replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
			// Date: 18.11.2026
			// Joins the resolved local sim_rtl_flist_path directory and sim_rtl_flist_name.
			// Date, time, and test-bench tokens stay. Empty when either part is empty.
			//-----
			QString TestBench::GetSimRtlFileListLocalPathFileName(const QString& designTopName, const QDateTime& dt) const
			{
				const QString joined = Local::JoinPathAndName(_SimRtlFileListPathLocal, _SimRtlFileListNameContext);
				return Local::ReplaceDateTimeTokens(joined, designTopName, dt);
			}

			//-----
			// Function: TestBench::GetSimRtlFileListRemotePathFileName()
			// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — Replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
			// Date: 18.11.2026
			// Joins the resolved remote sim_rtl_flist_path directory and sim_rtl_flist_name.
			// Linux uses the local directory. Date, time, and test-bench tokens stay.
			//-----
			QString TestBench::GetSimRtlFileListRemotePathFileName(const QString& designTopName, const QDateTime& dt) const
			{
				const QString listPath = Local::RemoteOrLocal(_SimRtlFileListPathLocal, _SimRtlFileListPathRemote);
				const QString joined = Local::JoinPathAndName(listPath, _SimRtlFileListNameContext);
				return Local::ReplaceDateTimeTokens(joined, designTopName, dt);
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
