#pragma once

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
			// Changed: 18.11.2026 — GetTBName, the tb path getters, and the sim RTL file-list
			// getters replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
			// Changed: 18.11.2026 — Store the raw JSON text plus local and remote paths for
			// test_bench.sh_path_file, awm_log_path_file, tb_path, tb_name,
			// sim_rtl_flist_path, and sim_rtl_flist_name.
			// GetTBName replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm}. ${AWM_TEST_BENCH} stays.
			// Changed: 18.11.2026 — Also stores local and remote test_bench sim_rtl.f paths.
			// Changed: 18.11.2026 — Getters do not take QDateTime and do not replace tokens.
			// ${AWM_DATE_*}, ${AWM_TIME_*}, and ${AWM_TEST_BENCH} stay in the returned string.
			// Changed: 18.11.2026 — Getters take QDateTime and replace ${AWM_DATE_*} and ${AWM_TIME_*}.
			// Stored strings still keep the tokens. ${AWM_TEST_BENCH} stays for the caller.
			// Changed: 18.11.2026 — Also stores local and remote test_bench.path directories.
			// ${AWM_TEST_BENCH}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm} stay in the stored path.
			// Changed: 17.11.2026 — log_path is a directory. log_file_name is the bare file name.
			// Joined file paths are built by the path-file getters.
			// Changed: 17.11.2026 — Also stores local and remote test_bench.log_file paths.
			/*!
			 * Raw and resolved paths of the make-testbench script, log file, output directory, and RTL list.
			 * Added: 16.11.2026
			 *
			 * Context getters return the raw JSON string. Local and remote getters replace a
			 * leading $(REPO_*) or ${REPO_*}. On Linux the remote getters return the local
			 * paths. GetTBName(), GetTBLocalPathName(), GetTBRemotePathName(), and the two
			 * sim RTL file-list getters replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD},
			 * ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}. Context getters leave those tokens.
			 */
			class AL_SIM_EXPORT TestBench
			{
			public:
				// Changed: 18.11.2026 — Store raw context plus local and remote paths for
				// sh_path_file, awm_log_path_file, tb_path, tb_name, sim_rtl_flist_path,
				// and sim_rtl_flist_name. awm_log_path_file is one file path.
				// Changed: 18.11.2026 — Also store local and remote test_bench sim_rtl.f paths.
				// Changed: 18.11.2026 — Also store local and remote test_bench.path directories.
				// Changed: 17.11.2026 — Store log_path directories and one log_file_name.
				// Changed: 17.11.2026 — Also store local and remote test_bench.log_file paths.
				/*!
				 * Store the raw and resolved make-testbench script, log, directory, and RTL-list paths.
				 * Added: 16.11.2026
				 *
				 * Empty strings are kept. On Linux the remote arguments are stored but
				 * the remote getters return the local paths. Context strings are the raw
				 * JSON values. Resolved directories may still contain ${AWM_TEST_BENCH},
				 * ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
				 *
				 * @param [in] shContext Raw test_bench.sh_path_file value.
				 * @param [in] shLocalPathFileName Local test_bench.sh_path_file path.
				 * @param [in] shRemotePathFileName Remote test_bench.sh_path_file path.
				 * @param [in] awmLogContext Raw test_bench.awm_log_path_file value.
				 * @param [in] awmLogLocalPathFileName Local test_bench.awm_log_path_file path.
				 * @param [in] awmLogRemotePathFileName Remote test_bench.awm_log_path_file path.
				 * @param [in] tbPathContext Raw test_bench.tb_path value.
				 * @param [in] tbPathLocal Local test_bench.tb_path directory.
				 * @param [in] tbPathRemote Remote test_bench.tb_path directory.
				 * @param [in] tbNameContext Raw test_bench.tb_name value.
				 * @param [in] simRtlFileListPathContext Raw test_bench.sim_rtl_flist_path value.
				 * @param [in] simRtlFileListPathLocal Local directory after #{...} expansion and repo resolution.
				 * @param [in] simRtlFileListPathRemote Remote directory after #{...} expansion and repo resolution.
				 * @param [in] simRtlFileListNameContext Raw test_bench.sim_rtl_flist_name value.
				 */
				TestBench(
					const QString& shContext = QString(),
					const QString& shLocalPathFileName = QString(),
					const QString& shRemotePathFileName = QString(),
					const QString& awmLogContext = QString(),
					const QString& awmLogLocalPathFileName = QString(),
					const QString& awmLogRemotePathFileName = QString(),
					const QString& tbPathContext = QString(),
					const QString& tbPathLocal = QString(),
					const QString& tbPathRemote = QString(),
					const QString& tbNameContext = QString(),
					const QString& simRtlFileListPathContext = QString(),
					const QString& simRtlFileListPathLocal = QString(),
					const QString& simRtlFileListPathRemote = QString(),
					const QString& simRtlFileListNameContext = QString());

			public:
				//test_bench.sh_path_file
				/*!
				 * Raw make-testbench script path.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.sh_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetShContext() const;

				/*!
				 * Local make-testbench script path.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.sh_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetShLocalPathFileName() const;

				/*!
				 * Remote make-testbench script path.
				 * Added: 18.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return test_bench.sh_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetShRemotePathFileName() const;

				/*!
				 * Mutable local make-testbench script path stored from test_bench.sh_path_file.
				 * Added: 18.11.2026
				 *
				 * The JSON loader writes this string. Repo tokens are already resolved.
				 *
				 * @return Stored local script path.
				 */
				QString& StoredShLocalPathFileName();

				//test_bench.awm_log_path_file
				/*!
				 * Raw make-testbench log file path.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.awm_log_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetAwmLogContext() const;

				/*!
				 * Local make-testbench log file path.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.awm_log_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetAwmLogLocalPathFileName() const;

				/*!
				 * Remote make-testbench log file path.
				 * Added: 18.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return test_bench.awm_log_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetAwmLogRemotePathFileName() const;

				//test_bench.tb_path,  tb_name
				/*!
				 * Raw test-bench parent directory.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.tb_path as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetTBPathContext() const;

				/*!
				 * Raw test-bench directory name.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.tb_name as written. ${AWM_TEST_BENCH}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm} stay.
				 */
				QString GetTBNameContext() const;

				/*!
				 * Remote test-bench parent directory.
				 * Added: 19.11.2026
				 *
				 * On Linux this is the local directory. The directory is test_bench.tb_path
				 * after repo resolution. tb_name is not appended.
				 *
				 * @return Resolved remote parent directory, or the local directory on Linux.
				 */
				QString GetTBRemotePath() const;

				// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
				// Changed: 18.11.2026 — Also replace ${AWM_DESIGN_TOP} with designTopName.
				/*!
				 * Test-bench directory name with the design name and job clock applied.
				 * Added: 18.11.2026
				 *
				 * Replaces ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * An invalid dt leaves the date and time tokens.
				 *
				 * @param [in] designTopName Value for ${AWM_DESIGN_TOP}.
				 * @param [in] dt Clock used for ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * @return test_bench.tb_name with those tokens replaced.
				 */
				QString GetTBName(const QString& designTopName, const QDateTime& dt) const;

				// Changed: 19.11.2026 — The job clock also replaces ${AWM_TIME_HHmmss}. ss is the two-digit second.
				// Changed: 18.11.2026 — Pass designTopName into GetTBName().
				/*!
				 * Local test-bench directory for one design name and job clock.
				 * Added: 18.11.2026
				 *
				 * Joins the local test_bench.tb_path and GetTBName(). Empty when either part is empty.
				 *
				 * @param [in] designTopName Value for ${AWM_DESIGN_TOP}.
				 * @param [in] dt Clock used for ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * @return Joined local directory with those tokens replaced.
				 */
				QString GetTBLocalPathName(const QString& designTopName, const QDateTime& dt) const;

				// Changed: 19.11.2026 — The job clock also replaces ${AWM_TIME_HHmmss}. ss is the two-digit second.
				// Changed: 18.11.2026 — Pass designTopName into GetTBName().
				/*!
				 * Remote test-bench directory for one design name and job clock.
				 * Added: 18.11.2026
				 *
				 * Joins the remote test_bench.tb_path and GetTBName(). On Linux the directory
				 * is the local directory. Empty when either part is empty.
				 *
				 * @param [in] designTopName Value for ${AWM_DESIGN_TOP}.
				 * @param [in] dt Clock used for ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * @return Joined remote directory with those tokens replaced.
				 */
				QString GetTBRemotePathName(const QString& designTopName,const QDateTime& dt) const;

				//test_bench.sim_rtl_flist_path/sim_rtl_flist_name
				/*!
				 * Raw RTL file-list directory template.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.sim_rtl_flist_path as written. #{...}, ${REPO_*}, and ${AWM_*} stay.
				 */
				QString GetSimRtlFileListPathContext() const;

				/*!
				 * Raw RTL file-list file name.
				 * Added: 18.11.2026
				 *
				 * @return test_bench.sim_rtl_flist_name as written. Empty when the key is missing.
				 */
				QString GetSimRtlFileListNameContext() const;

				// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
				// Changed: 18.11.2026 — Replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
				/*!
				 * Local RTL file-list path.
				 * Added: 18.11.2026
				 *
				 * Joins the local directory, after #{...} expansion and repo resolution, with
				 * sim_rtl_flist_name, then replaces ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD},
				 * ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}. Empty when either part is empty.
				 *
				 * @param [in] designTopName Value for ${AWM_DESIGN_TOP}.
				 * @param [in] dt Clock used for ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * @return Joined local file path with those tokens replaced.
				 */
				QString GetSimRtlFileListLocalPathFileName(const QString& designTopName, const QDateTime& dt) const;

				// Changed: 19.11.2026 — Also replace ${AWM_TIME_HHmmss}. ss is the two-digit second.
				// Changed: 18.11.2026 — Replace ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, and ${AWM_TIME_HHmm}.
				/*!
				 * Remote RTL file-list path.
				 * Added: 18.11.2026
				 *
				 * Joins the remote directory with sim_rtl_flist_name, then replaces
				 * ${AWM_DESIGN_TOP}, ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * On Linux the directory is the local directory. Empty when either part is empty.
				 *
				 * @param [in] designTopName Value for ${AWM_DESIGN_TOP}.
				 * @param [in] dt Clock used for ${AWM_DATE_MMDD}, ${AWM_TIME_HHmmss}, and ${AWM_TIME_HHmm}.
				 * @return Joined remote file path with those tokens replaced, or the local file path on Linux.
				 */
				QString GetSimRtlFileListRemotePathFileName(const QString& designTopName,const QDateTime& dt) const;

			private:
				//! Raw test_bench.sh_path_file value. Added: 18.11.2026
				QString _ShContext;

				//! Local path from test_bench.sh_path_file. Added: 18.11.2026
				QString _ShLocalPathFileName;

				//! Remote path from test_bench.sh_path_file. Unused on Linux. Added: 18.11.2026
				QString _ShRemotePathFileName;

				//! Raw test_bench.awm_log_path_file value. Added: 18.11.2026
				QString _AwmLogContext;

				//! Local file from test_bench.awm_log_path_file. Added: 18.11.2026
				QString _AwmLogLocalPathFileName;

				//! Remote file from test_bench.awm_log_path_file. Unused on Linux. Added: 18.11.2026
				QString _AwmLogRemotePathFileName;

				//! Raw test_bench.tb_path value. Added: 18.11.2026
				QString _TBPathContext;

				//! Local directory from test_bench.tb_path. Added: 18.11.2026
				QString _TBPathLocal;

				//! Remote directory from test_bench.tb_path. Unused on Linux. Added: 18.11.2026
				QString _TBPathRemote;

				//! Raw test_bench.tb_name value. Added: 18.11.2026
				QString _TBNameContext;

				//! Raw test_bench.sim_rtl_flist_path value. Added: 18.11.2026
				QString _SimRtlFileListPathContext;

				//! Local directory from test_bench.sim_rtl_flist_path after #{...} and repo resolution. Added: 18.11.2026
				QString _SimRtlFileListPathLocal;

				//! Remote directory from test_bench.sim_rtl_flist_path after #{...} and repo resolution. Unused on Linux. Added: 18.11.2026
				QString _SimRtlFileListPathRemote;

				//! Raw test_bench.sim_rtl_flist_name value. Added: 18.11.2026
				QString _SimRtlFileListNameContext;
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
