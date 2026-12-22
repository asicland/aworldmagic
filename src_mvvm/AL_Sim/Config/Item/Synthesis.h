#pragma once

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 14.12.2026 — Also store awm_gen_file_path, awm_gen_file_sdc_list, and
			// awm_gen_file_verilog_list. List contexts keep #{...}.
			// Changed: 24.11.2026 — ${AWM_TIME_HHmmss} stays in the returned string for the remote shell.
			// ss is the two-digit second.
			/*!
			 * Raw and resolved paths of the synthesis script, log, and generated file lists.
			 * Added: 24.11.2026
			 *
			 * Context getters return the raw JSON string. Local and remote getters replace a
			 * leading $(REPO_*) or ${REPO_*}. On Linux the remote getters return the local
			 * paths. ${AWM_*} tokens, including ${AWM_TIME_HHmmss}, stay in the returned string.
			 * awm_gen_file_sdc_list and awm_gen_file_verilog_list expand #{...} before that
			 * repo replacement. Their context getters keep #{...}.
			 */
			class AL_SIM_EXPORT Synthesis
			{
			public:
				// Changed: 14.12.2026 — Also store awm_gen_file_path, awm_gen_file_sdc_list, and
				// awm_gen_file_verilog_list. List local and remote paths are after #{...} expansion.
				/*!
				 * Store the raw and resolved synthesis script, log, and generated-list paths.
				 * Added: 24.11.2026
				 *
				 * Empty strings are kept. On Linux the remote arguments are stored but
				 * the remote getters return the local paths. Context strings are the raw
				 * JSON values. List contexts keep #{...}.
				 *
				 * @param [in] shContext Raw synthesis.sh_path_file value.
				 * @param [in] shLocalPathFileName Local synthesis.sh_path_file path.
				 * @param [in] shRemotePathFileName Remote synthesis.sh_path_file path.
				 * @param [in] awmLogContext Raw synthesis.awm_log_path_file value.
				 * @param [in] awmLogLocalPathFileName Local synthesis.awm_log_path_file path.
				 * @param [in] awmLogRemotePathFileName Remote synthesis.awm_log_path_file path.
				 * @param [in] awmGenFilePathContext Raw synthesis.awm_gen_file_path value.
				 * @param [in] awmGenFilePathLocal Local synthesis.awm_gen_file_path directory.
				 * @param [in] awmGenFilePathRemote Remote synthesis.awm_gen_file_path directory.
				 * @param [in] awmGenFileSdcListContext Raw synthesis.awm_gen_file_sdc_list value.
				 * @param [in] awmGenFileSdcListLocal Local synthesis.awm_gen_file_sdc_list path.
				 * @param [in] awmGenFileSdcListRemote Remote synthesis.awm_gen_file_sdc_list path.
				 * @param [in] awmGenFileVerilogListContext Raw synthesis.awm_gen_file_verilog_list value.
				 * @param [in] awmGenFileVerilogListLocal Local synthesis.awm_gen_file_verilog_list path.
				 * @param [in] awmGenFileVerilogListRemote Remote synthesis.awm_gen_file_verilog_list path.
				 */
				Synthesis(
					const QString& shContext = QString(),
					const QString& shLocalPathFileName = QString(),
					const QString& shRemotePathFileName = QString(),
					const QString& awmLogContext = QString(),
					const QString& awmLogLocalPathFileName = QString(),
					const QString& awmLogRemotePathFileName = QString(),
					const QString& awmGenFilePathContext = QString(),
					const QString& awmGenFilePathLocal = QString(),
					const QString& awmGenFilePathRemote = QString(),
					const QString& awmGenFileSdcListContext = QString(),
					const QString& awmGenFileSdcListLocal = QString(),
					const QString& awmGenFileSdcListRemote = QString(),
					const QString& awmGenFileVerilogListContext = QString(),
					const QString& awmGenFileVerilogListLocal = QString(),
					const QString& awmGenFileVerilogListRemote = QString());

			public:
				//synthesis.sh_path_file
				/*!
				 * Raw synthesis script path.
				 * Added: 24.11.2026
				 *
				 * @return synthesis.sh_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetShContext() const;

				/*!
				 * Local synthesis script path.
				 * Added: 24.11.2026
				 *
				 * @return synthesis.sh_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetShLocalPathFileName() const;

				/*!
				 * Remote synthesis script path.
				 * Added: 24.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return synthesis.sh_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetShRemotePathFileName() const;

				/*!
				 * Mutable local synthesis script path stored from synthesis.sh_path_file.
				 * Added: 24.11.2026
				 *
				 * The JSON loader writes this string. Repo tokens are already resolved.
				 *
				 * @return Stored local script path.
				 */
				QString& StoredShLocalPathFileName();

				//synthesis.awm_log_path_file
				/*!
				 * Raw synthesis log file path.
				 * Added: 24.11.2026
				 *
				 * @return synthesis.awm_log_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetAwmLogContext() const;

				/*!
				 * Local synthesis log file path.
				 * Added: 24.11.2026
				 *
				 * @return synthesis.awm_log_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetAwmLogLocalPathFileName() const;

				/*!
				 * Remote synthesis log file path.
				 * Added: 24.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return synthesis.awm_log_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetAwmLogRemotePathFileName() const;

				//synthesis.awm_gen_file_path
				/*!
				 * Raw generated-file directory.
				 * Added: 14.12.2026
				 *
				 * @return synthesis.awm_gen_file_path as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetAwmGenFilePathContext() const;

				/*!
				 * Local generated-file directory.
				 * Added: 14.12.2026
				 *
				 * @return synthesis.awm_gen_file_path with the local repo root. Empty when the key is missing.
				 */
				QString GetAwmGenFilePathLocal() const;

				/*!
				 * Remote generated-file directory.
				 * Added: 14.12.2026
				 *
				 * On Linux this is the local directory.
				 *
				 * @return synthesis.awm_gen_file_path with the remote repo root, or the local directory on Linux.
				 */
				QString GetAwmGenFilePathRemote() const;

				//synthesis.awm_gen_file_sdc_list
				/*!
				 * Raw SDC file-list path.
				 * Added: 14.12.2026
				 *
				 * @return synthesis.awm_gen_file_sdc_list as written. #{...} and ${REPO_*} stay. Empty when the key is missing.
				 */
				QString GetAwmGenFileSdcListContext() const;

				/*!
				 * Local SDC file-list path.
				 * Added: 14.12.2026
				 *
				 * #{...} is already expanded. ${REPO_*} uses the local repo root.
				 *
				 * @return Local synthesis.awm_gen_file_sdc_list path. Empty when the key is missing.
				 */
				QString GetAwmGenFileSdcListLocalPathFileName() const;

				/*!
				 * Remote SDC file-list path.
				 * Added: 14.12.2026
				 *
				 * On Linux this is the local path. #{...} is already expanded.
				 *
				 * @return Remote synthesis.awm_gen_file_sdc_list path, or the local path on Linux.
				 */
				QString GetAwmGenFileSdcListRemotePathFileName() const;

				//synthesis.awm_gen_file_verilog_list
				/*!
				 * Raw Verilog file-list path.
				 * Added: 14.12.2026
				 *
				 * @return synthesis.awm_gen_file_verilog_list as written. #{...} and ${REPO_*} stay. Empty when the key is missing.
				 */
				QString GetAwmGenFileVerilogListContext() const;

				/*!
				 * Local Verilog file-list path.
				 * Added: 14.12.2026
				 *
				 * #{...} is already expanded. ${REPO_*} uses the local repo root.
				 *
				 * @return Local synthesis.awm_gen_file_verilog_list path. Empty when the key is missing.
				 */
				QString GetAwmGenFileVerilogListLocalPathFileName() const;

				/*!
				 * Remote Verilog file-list path.
				 * Added: 14.12.2026
				 *
				 * On Linux this is the local path. #{...} is already expanded.
				 *
				 * @return Remote synthesis.awm_gen_file_verilog_list path, or the local path on Linux.
				 */
				QString GetAwmGenFileVerilogListRemotePathFileName() const;

			private:
				//! Raw synthesis.sh_path_file value. Added: 24.11.2026
				QString _ShContext;

				//! Local path from synthesis.sh_path_file. Added: 24.11.2026
				QString _ShLocalPathFileName;

				//! Remote path from synthesis.sh_path_file. Unused on Linux. Added: 24.11.2026
				QString _ShRemotePathFileName;

				//! Raw synthesis.awm_log_path_file value. Added: 24.11.2026
				QString _AwmLogContext;

				//! Local file from synthesis.awm_log_path_file. Added: 24.11.2026
				QString _AwmLogLocalPathFileName;

				//! Remote file from synthesis.awm_log_path_file. Unused on Linux. Added: 24.11.2026
				QString _AwmLogRemotePathFileName;

				//! Raw synthesis.awm_gen_file_path value. Added: 14.12.2026
				QString _AwmGenFilePathContext;

				//! Local directory from synthesis.awm_gen_file_path. Added: 14.12.2026
				QString _AwmGenFilePathLocal;

				//! Remote directory from synthesis.awm_gen_file_path. Unused on Linux. Added: 14.12.2026
				QString _AwmGenFilePathRemote;

				//! Raw synthesis.awm_gen_file_sdc_list value. #{...} stays. Added: 14.12.2026
				QString _AwmGenFileSdcListContext;

				//! Local file from synthesis.awm_gen_file_sdc_list after #{...} expansion. Added: 14.12.2026
				QString _AwmGenFileSdcListLocalPathFileName;

				//! Remote file from synthesis.awm_gen_file_sdc_list. Unused on Linux. Added: 14.12.2026
				QString _AwmGenFileSdcListRemotePathFileName;

				//! Raw synthesis.awm_gen_file_verilog_list value. #{...} stays. Added: 14.12.2026
				QString _AwmGenFileVerilogListContext;

				//! Local file from synthesis.awm_gen_file_verilog_list after #{...} expansion. Added: 14.12.2026
				QString _AwmGenFileVerilogListLocalPathFileName;

				//! Remote file from synthesis.awm_gen_file_verilog_list. Unused on Linux. Added: 14.12.2026
				QString _AwmGenFileVerilogListRemotePathFileName;
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
