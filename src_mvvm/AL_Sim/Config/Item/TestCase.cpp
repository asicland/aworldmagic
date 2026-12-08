#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Item/TestCase.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			//-----
			// Function: TestCase::TestCase()
			// Changed: 17.11.2026 — Also store regression_sh_file, regression_log_path, and
			// regression_log_file_name. Log directory tokens stay unresolved.
			// Changed: 17.11.2026 — Also store tc_build_sh_file, tc_build_log_path, and
			// tc_build_log_file_name. Log directory tokens stay unresolved.
			// Date: 16.11.2026
			// Stores the local and remote testcase XML and source paths.
			//-----
			TestCase::TestCase(
				const QString& xmlLocalPathFileName,
				const QString& xmlRemotePathFileName,
				const QString& sourceLocalPathName,
				const QString& sourceRemotePathName,
				const QString& tcBuildShLocalPathFileName,
				const QString& tcBuildShRemotePathFileName,
				const QString& tcBuildLogLocalPath,
				const QString& tcBuildLogRemotePath,
				const QString& tcBuildLogFileName,
				const QString& regressionShLocalPathFileName,
				const QString& regressionShRemotePathFileName,
				const QString& regressionLogLocalPath,
				const QString& regressionLogRemotePath,
				const QString& regressionLogFileName)
				: _XmlLocalPathFileName(xmlLocalPathFileName)
				, _XmlRemotePathFileName(xmlRemotePathFileName)
				, _SourceLocalPathName(sourceLocalPathName)
				, _SourceRemotePathName(sourceRemotePathName)
				, _TcBuildShLocalPathFileName(tcBuildShLocalPathFileName)
				, _TcBuildShRemotePathFileName(tcBuildShRemotePathFileName)
				, _TcBuildLogLocalPath(tcBuildLogLocalPath)
				, _TcBuildLogRemotePath(tcBuildLogRemotePath)
				, _TcBuildLogFileName(tcBuildLogFileName)
				, _RegressionShLocalPathFileName(regressionShLocalPathFileName)
				, _RegressionShRemotePathFileName(regressionShRemotePathFileName)
				, _RegressionLogLocalPath(regressionLogLocalPath)
				, _RegressionLogRemotePath(regressionLogRemotePath)
				, _RegressionLogFileName(regressionLogFileName)
			{
			}

			//-----
			// Function: TestCase::GetXmlLocalPathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 16.11.2026
			// Returns the local testcase XML path.
			//-----
			QString TestCase::GetXmlLocalPathFileName() const
			{
				return _XmlLocalPathFileName;
			}

			//-----
			// Function: TestCase::GetXmlRemotePathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 16.11.2026
			// Returns the remote testcase XML path. Linux returns the local path.
			//-----
			QString TestCase::GetXmlRemotePathFileName() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _XmlRemotePathFileName;
#else
				return _XmlLocalPathFileName;
#endif
			}

			//-----
			// Function: TestCase::GetSourceLocalPathName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 16.11.2026
			// Returns the local testcase source directory.
			//-----
			QString TestCase::GetSourceLocalPathName() const
			{
				return _SourceLocalPathName;
			}

			//-----
			// Function: TestCase::GetSourceRemotePathName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 16.11.2026
			// Returns the remote testcase source directory. Linux returns the local directory.
			//-----
			QString TestCase::GetSourceRemotePathName() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _SourceRemotePathName;
#else
				return _SourceLocalPathName;
#endif
			}

			//-----
			// Function: TestCase::GetTcBuildShLocalPathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the local testcase-build script path from tc_build_sh_file.
			//-----
			QString TestCase::GetTcBuildShLocalPathFileName() const
			{
				return _TcBuildShLocalPathFileName;
			}

			//-----
			// Function: TestCase::GetTcBuildShRemotePathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the remote testcase-build script path. Linux returns the local path.
			//-----
			QString TestCase::GetTcBuildShRemotePathFileName() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _TcBuildShRemotePathFileName;
#else
				return _TcBuildShLocalPathFileName;
#endif
			}

			//-----
			// Function: TestCase::GetTcBuildLogLocalPath()
			// Changed: 18.11.2026 — Drop QDateTime. ${AWM_DATE_*}, ${AWM_TIME_*}, ${AWM_TEST_BENCH}, and ${AWM_TEST_CASE} stay.
			// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
			// Date: 17.11.2026
			// Returns the local log directory from tc_build_log_path.
			//-----
			QString TestCase::GetTcBuildLogLocalPath() const
			{
				return _TcBuildLogLocalPath;
			}

			//-----
			// Function: TestCase::GetTcBuildLogRemotePath()
			// Changed: 18.11.2026 — Drop QDateTime. ${AWM_DATE_*}, ${AWM_TIME_*}, ${AWM_TEST_BENCH}, and ${AWM_TEST_CASE} stay.
			// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
			// Date: 17.11.2026
			// Returns the remote log directory. Linux returns the local directory.
			//-----
			QString TestCase::GetTcBuildLogRemotePath() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _TcBuildLogRemotePath;
#else
				return _TcBuildLogLocalPath;
#endif
			}

			//-----
			// Function: TestCase::GetTcBuildLogLocalPathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Join the stored directory and file name. Tokens stay.
			// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
			// Date: 17.11.2026
			// Joins the local log directory and the bare log file name.
			//-----
			QString TestCase::GetTcBuildLogLocalPathFileName() const
			{
				const QString logPath = GetTcBuildLogLocalPath();
				const QString logFileName = GetTcBuildLogFileName();
				if (logPath.isEmpty() || logFileName.isEmpty())
				{
					return QString();
				}

				return QDir::cleanPath(logPath + QStringLiteral("/") + logFileName);
			}

			//-----
			// Function: TestCase::GetTcBuildLogRemotePathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Join the stored directory and file name. Tokens stay.
			// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
			// Date: 17.11.2026
			// Joins the remote log directory and the bare log file name.
			// Linux uses the local directory.
			//-----
			QString TestCase::GetTcBuildLogRemotePathFileName() const
			{
				const QString logPath = GetTcBuildLogRemotePath();
				const QString logFileName = GetTcBuildLogFileName();
				if (logPath.isEmpty() || logFileName.isEmpty())
				{
					return QString();
				}

				return QDir::cleanPath(logPath + QStringLiteral("/") + logFileName);
			}

			//-----
			// Function: TestCase::GetTcBuildLogFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the bare log file name from tc_build_log_file_name.
			//-----
			QString TestCase::GetTcBuildLogFileName() const
			{
				return _TcBuildLogFileName;
			}

			//-----
			// Function: TestCase::GetRegressionShLocalPathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the local regression script path from regression_sh_file.
			//-----
			QString TestCase::GetRegressionShLocalPathFileName() const
			{
				return _RegressionShLocalPathFileName;
			}

			//-----
			// Function: TestCase::GetRegressionShRemotePathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the remote regression script path. Linux returns the local path.
			//-----
			QString TestCase::GetRegressionShRemotePathFileName() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _RegressionShRemotePathFileName;
#else
				return _RegressionShLocalPathFileName;
#endif
			}

			//-----
			// Function: TestCase::GetRegressionLogLocalPath()
			// Changed: 18.11.2026 — Drop QDateTime. ${AWM_DATE_*}, ${AWM_TIME_*}, ${AWM_TEST_BENCH}, and ${AWM_TEST_CASE} stay.
			// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
			// Date: 17.11.2026
			// Returns the local log directory from regression_log_path.
			//-----
			QString TestCase::GetRegressionLogLocalPath() const
			{
				return _RegressionLogLocalPath;
			}

			//-----
			// Function: TestCase::GetRegressionLogRemotePath()
			// Changed: 18.11.2026 — Drop QDateTime. ${AWM_DATE_*}, ${AWM_TIME_*}, ${AWM_TEST_BENCH}, and ${AWM_TEST_CASE} stay.
			// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
			// Date: 17.11.2026
			// Returns the remote log directory. Linux returns the local directory.
			//-----
			QString TestCase::GetRegressionLogRemotePath() const
			{
#if (AWM_OS == AWM_OS_WIN)
				return _RegressionLogRemotePath;
#else
				return _RegressionLogLocalPath;
#endif
			}

			//-----
			// Function: TestCase::GetRegressionLogLocalPathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Join the stored directory and file name. Tokens stay.
			// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
			// Date: 17.11.2026
			// Joins the local log directory and the bare log file name.
			//-----
			QString TestCase::GetRegressionLogLocalPathFileName() const
			{
				const QString logPath = GetRegressionLogLocalPath();
				const QString logFileName = GetRegressionLogFileName();
				if (logPath.isEmpty() || logFileName.isEmpty())
				{
					return QString();
				}

				return QDir::cleanPath(logPath + QStringLiteral("/") + logFileName);
			}

			//-----
			// Function: TestCase::GetRegressionLogRemotePathFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Join the stored directory and file name. Tokens stay.
			// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
			// Date: 17.11.2026
			// Joins the remote log directory and the bare log file name.
			// Linux uses the local directory.
			//-----
			QString TestCase::GetRegressionLogRemotePathFileName() const
			{
				const QString logPath = GetRegressionLogRemotePath();
				const QString logFileName = GetRegressionLogFileName();
				if (logPath.isEmpty() || logFileName.isEmpty())
				{
					return QString();
				}

				return QDir::cleanPath(logPath + QStringLiteral("/") + logFileName);
			}

			//-----
			// Function: TestCase::GetRegressionLogFileName()
			// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
			// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Date: 17.11.2026
			// Returns the bare log file name from regression_log_file_name.
			//-----
			QString TestCase::GetRegressionLogFileName() const
			{
				return _RegressionLogFileName;
			}

			//-----
			// Function: TestCase::StoredXmlLocalPathFileName()
			// Date: 18.11.2026
			// Returns the stored local XML path so the JSON loader can replace it.
			// Date and time tokens are not expanded.
			//-----
			QString& TestCase::StoredXmlLocalPathFileName()
			{
				return _XmlLocalPathFileName;
			}

			//-----
			// Function: TestCase::StoredSourceLocalPathName()
			// Date: 18.11.2026
			// Returns the stored local source directory so the JSON loader can replace it.
			// Date and time tokens are not expanded.
			//-----
			QString& TestCase::StoredSourceLocalPathName()
			{
				return _SourceLocalPathName;
			}

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
