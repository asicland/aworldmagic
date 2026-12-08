#pragma once

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 19.11.2026 — ${AWM_TIME_HHmmss} stays in the stored text for the remote shell.
			// ss is the two-digit second.
			// Changed: 18.11.2026 — Getters do not take QDateTime and do not replace tokens.
			// ${AWM_DATE_*}, ${AWM_TIME_*}, ${AWM_TEST_BENCH}, and ${AWM_TEST_CASE} stay.
			// Changed: 18.11.2026 — Getters take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Stored strings still keep the tokens. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay for the caller.
			// Changed: 17.11.2026 — Also stores regression_sh_file, regression_log_path, and regression_log_file_name.
			// Changed: 17.11.2026 — Also stores tc_build_sh_file, tc_build_log_path, and tc_build_log_file_name.
			/*!
			 * Local and remote paths for the simulation testcase config.
			 * Added: 16.11.2026
			 *
			 * xml paths come from test_case.xml_file. Source paths come from
			 * test_case.source_path. Build script and log paths come from
			 * test_case.tc_build_sh_file, test_case.tc_build_log_path, and
			 * test_case.tc_build_log_file_name. Regression script and log paths come
			 * from test_case.regression_sh_file, test_case.regression_log_path, and
			 * test_case.regression_log_file_name. On Linux the remote getters return
			 * the local paths. Getters return the stored string. ${AWM_DATE_*},
			 * ${AWM_TIME_*} (including ${AWM_TIME_HHmmss}), ${AWM_TEST_BENCH}, and
			 * ${AWM_TEST_CASE} stay in the text.
			 */
			class AL_SIM_EXPORT TestCase
			{
			public:
				// Changed: 17.11.2026 — Also store the regression script, log directory, and log file name.
				// Changed: 17.11.2026 — Also store the tc_build script, log directory, and log file name.
				/*!
				 * Store the resolved testcase XML, source, build, and regression paths.
				 * Added: 16.11.2026
				 *
				 * Empty strings are kept. On Linux the remote arguments are stored but
				 * the remote getters return the local paths.
				 *
				 * @param [in] xmlLocalPathFileName Absolute local test_case.xml_file path.
				 * @param [in] xmlRemotePathFileName Absolute remote test_case.xml_file path.
				 * @param [in] sourceLocalPathName Absolute local test_case.source_path directory.
				 * @param [in] sourceRemotePathName Absolute remote test_case.source_path directory.
				 * @param [in] tcBuildShLocalPathFileName Absolute local test_case.tc_build_sh_file path.
				 * @param [in] tcBuildShRemotePathFileName Absolute remote test_case.tc_build_sh_file path.
				 * @param [in] tcBuildLogLocalPath Local test_case.tc_build_log_path directory.
				 * @param [in] tcBuildLogRemotePath Remote test_case.tc_build_log_path directory.
				 * @param [in] tcBuildLogFileName Bare test_case.tc_build_log_file_name.
				 * @param [in] regressionShLocalPathFileName Absolute local test_case.regression_sh_file path.
				 * @param [in] regressionShRemotePathFileName Absolute remote test_case.regression_sh_file path.
				 * @param [in] regressionLogLocalPath Local test_case.regression_log_path directory.
				 * @param [in] regressionLogRemotePath Remote test_case.regression_log_path directory.
				 * @param [in] regressionLogFileName Bare test_case.regression_log_file_name.
				 */
				TestCase(
					const QString& xmlLocalPathFileName = QString(),
					const QString& xmlRemotePathFileName = QString(),
					const QString& sourceLocalPathName = QString(),
					const QString& sourceRemotePathName = QString(),
					const QString& tcBuildShLocalPathFileName = QString(),
					const QString& tcBuildShRemotePathFileName = QString(),
					const QString& tcBuildLogLocalPath = QString(),
					const QString& tcBuildLogRemotePath = QString(),
					const QString& tcBuildLogFileName = QString(),
					const QString& regressionShLocalPathFileName = QString(),
					const QString& regressionShRemotePathFileName = QString(),
					const QString& regressionLogLocalPath = QString(),
					const QString& regressionLogRemotePath = QString(),
					const QString& regressionLogFileName = QString());

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Local testcase XML path.
				 * Added: 16.11.2026
				 *
				 * @return Stored local path with date, time, test-bench, and test-case tokens unchanged. Empty when that key was not resolved.
				 */
				QString GetXmlLocalPathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Remote testcase XML path.
				 * Added: 16.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return Stored remote path, or the local path on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetXmlRemotePathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Local testcase source directory.
				 * Added: 16.11.2026
				 *
				 * @return Stored local directory with date, time, test-bench, and test-case tokens unchanged. Empty when that key was not resolved.
				 */
				QString GetSourceLocalPathName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Remote testcase source directory.
				 * Added: 16.11.2026
				 *
				 * On Linux this is the local directory.
				 *
				 * @return Stored remote directory, or the local directory on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetSourceRemotePathName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Local testcase-build script path.
				 * Added: 17.11.2026
				 *
				 * @return Stored local path with date, time, test-bench, and test-case tokens unchanged. Empty when tc_build_sh_file was not resolved.
				 */
				QString GetTcBuildShLocalPathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Remote testcase-build script path.
				 * Added: 17.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return Stored remote path, or the local path on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetTcBuildShRemotePathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Date, time, test-bench, and test-case tokens stay.
				// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
				/*!
				 * Local testcase-build log directory.
				 * Added: 17.11.2026
				 *
				 * ${AWM_TEST_BENCH}, ${AWM_TEST_CASE}, ${AWM_DATE_*}, and ${AWM_TIME_*}
				 * stay in the returned path.
				 *
				 * @return Stored local directory with date, time, test-bench, and test-case tokens unchanged. Empty when tc_build_log_path was not resolved.
				 */
				QString GetTcBuildLogLocalPath() const;

				// Changed: 18.11.2026 — Drop QDateTime. Date, time, test-bench, and test-case tokens stay.
				// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
				/*!
				 * Remote testcase-build log directory.
				 * Added: 17.11.2026
				 *
				 * On Linux this is the local directory. ${AWM_TEST_BENCH}, ${AWM_TEST_CASE},
				 * ${AWM_DATE_*}, and ${AWM_TIME_*} stay in the returned path.
				 *
				 * @return Stored remote directory, or the local directory on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetTcBuildLogRemotePath() const;

				// Changed: 18.11.2026 — Drop QDateTime. Join the stored parts. Tokens stay.
				// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
				/*!
				 * Local testcase-build log file path.
				 * Added: 17.11.2026
				 *
				 * Joins GetTcBuildLogLocalPath() and GetTcBuildLogFileName().
				 * Empty when either part is empty.
				 *
				 * @return Absolute local log file path with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetTcBuildLogLocalPathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Join the stored parts. Tokens stay.
				// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
				/*!
				 * Remote testcase-build log file path.
				 * Added: 17.11.2026
				 *
				 * Joins GetTcBuildLogRemotePath() and GetTcBuildLogFileName().
				 * On Linux the directory is the local directory. Empty when either
				 * part is empty.
				 *
				 * @return Absolute remote log file path with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetTcBuildLogRemotePathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Bare testcase-build log file name.
				 * Added: 17.11.2026
				 *
				 * @return Stored file name from tc_build_log_file_name with date, time, test-bench, and test-case tokens unchanged. Empty when missing.
				 */
				QString GetTcBuildLogFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Local regression script path.
				 * Added: 17.11.2026
				 *
				 * @return Stored local path with date, time, test-bench, and test-case tokens unchanged. Empty when regression_sh_file was not resolved.
				 */
				QString GetRegressionShLocalPathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Remote regression script path.
				 * Added: 17.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return Stored remote path, or the local path on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetRegressionShRemotePathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Date, time, test-bench, and test-case tokens stay.
				// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
				/*!
				 * Local regression log directory.
				 * Added: 17.11.2026
				 *
				 * ${AWM_TEST_BENCH}, ${AWM_TEST_CASE}, ${AWM_DATE_*}, and ${AWM_TIME_*}
				 * stay in the returned path.
				 *
				 * @return Stored local directory with date, time, test-bench, and test-case tokens unchanged. Empty when regression_log_path was not resolved.
				 */
				QString GetRegressionLogLocalPath() const;

				// Changed: 18.11.2026 — Drop QDateTime. Date, time, test-bench, and test-case tokens stay.
				// Changed: 18.11.2026 — Replace ${AWM_DATE_*} and ${AWM_TIME_*}. ${AWM_TEST_BENCH} and ${AWM_TEST_CASE} stay.
				/*!
				 * Remote regression log directory.
				 * Added: 17.11.2026
				 *
				 * On Linux this is the local directory. ${AWM_TEST_BENCH}, ${AWM_TEST_CASE},
				 * ${AWM_DATE_*}, and ${AWM_TIME_*} stay in the returned path.
				 *
				 * @return Stored remote directory, or the local directory on Linux, with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetRegressionLogRemotePath() const;

				// Changed: 18.11.2026 — Drop QDateTime. Join the stored parts. Tokens stay.
				// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
				/*!
				 * Local regression log file path.
				 * Added: 17.11.2026
				 *
				 * Joins GetRegressionLogLocalPath() and GetRegressionLogFileName().
				 * Empty when either part is empty.
				 *
				 * @return Absolute local log file path with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetRegressionLogLocalPathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Join the stored parts. Tokens stay.
				// Changed: 18.11.2026 — Expand date and time tokens in the directory and file name before joining.
				/*!
				 * Remote regression log file path.
				 * Added: 17.11.2026
				 *
				 * Joins GetRegressionLogRemotePath() and GetRegressionLogFileName().
				 * On Linux the directory is the local directory. Empty when either
				 * part is empty.
				 *
				 * @return Absolute remote log file path with date, time, test-bench, and test-case tokens unchanged.
				 */
				QString GetRegressionLogRemotePathFileName() const;

				// Changed: 18.11.2026 — Drop QDateTime. Return the stored string. Tokens stay.
				// Changed: 18.11.2026 — Take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}. Return by value.
				/*!
				 * Bare regression log file name.
				 * Added: 17.11.2026
				 *
				 * @return Stored file name from regression_log_file_name with date, time, test-bench, and test-case tokens unchanged. Empty when missing.
				 */
				QString GetRegressionLogFileName() const;

				/*!
				 * Mutable local testcase XML path stored from test_case.xml_file.
				 * Added: 18.11.2026
				 *
				 * The JSON loader writes this string. Date and time tokens are not expanded.
				 *
				 * @return Stored local path.
				 */
				QString& StoredXmlLocalPathFileName();

				/*!
				 * Mutable local testcase source directory stored from test_case.source_path.
				 * Added: 18.11.2026
				 *
				 * The JSON loader writes this string. Date and time tokens are not expanded.
				 *
				 * @return Stored local directory.
				 */
				QString& StoredSourceLocalPathName();

			private:
				//! Local path from test_case.xml_file. Added: 16.11.2026
				QString _XmlLocalPathFileName;

				//! Remote path from test_case.xml_file. Unused on Linux. Added: 16.11.2026
				QString _XmlRemotePathFileName;

				//! Local directory from test_case.source_path. Added: 16.11.2026
				QString _SourceLocalPathName;

				//! Remote directory from test_case.source_path. Unused on Linux. Added: 16.11.2026
				QString _SourceRemotePathName;

				//! Local path from test_case.tc_build_sh_file. Added: 17.11.2026
				QString _TcBuildShLocalPathFileName;

				//! Remote path from test_case.tc_build_sh_file. Unused on Linux. Added: 17.11.2026
				QString _TcBuildShRemotePathFileName;

				//! Local directory from test_case.tc_build_log_path. Added: 17.11.2026
				QString _TcBuildLogLocalPath;

				//! Remote directory from test_case.tc_build_log_path. Unused on Linux. Added: 17.11.2026
				QString _TcBuildLogRemotePath;

				//! Bare file name from test_case.tc_build_log_file_name. Added: 17.11.2026
				QString _TcBuildLogFileName;

				//! Local path from test_case.regression_sh_file. Added: 17.11.2026
				QString _RegressionShLocalPathFileName;

				//! Remote path from test_case.regression_sh_file. Unused on Linux. Added: 17.11.2026
				QString _RegressionShRemotePathFileName;

				//! Local directory from test_case.regression_log_path. Added: 17.11.2026
				QString _RegressionLogLocalPath;

				//! Remote directory from test_case.regression_log_path. Unused on Linux. Added: 17.11.2026
				QString _RegressionLogRemotePath;

				//! Bare file name from test_case.regression_log_file_name. Added: 17.11.2026
				QString _RegressionLogFileName;
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
