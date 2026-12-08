#pragma once

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 24.11.2026 — ${AWM_TIME_HHmmss} stays in the returned string for the remote shell.
			// ss is the two-digit second.
			/*!
			 * Raw and resolved paths of the synthesis script and log file.
			 * Added: 24.11.2026
			 *
			 * Context getters return the raw JSON string. Local and remote getters replace a
			 * leading $(REPO_*) or ${REPO_*}. On Linux the remote getters return the local
			 * paths. ${AWM_*} tokens, including ${AWM_TIME_HHmmss}, stay in the returned string.
			 */
			class AL_SIM_EXPORT Synthesis
			{
			public:
				/*!
				 * Store the raw and resolved synthesis script and log file paths.
				 * Added: 24.11.2026
				 *
				 * Empty strings are kept. On Linux the remote arguments are stored but
				 * the remote getters return the local paths. Context strings are the raw
				 * JSON values.
				 *
				 * @param [in] shContext Raw synthesis.sh_path_file value.
				 * @param [in] shLocalPathFileName Local synthesis.sh_path_file path.
				 * @param [in] shRemotePathFileName Remote synthesis.sh_path_file path.
				 * @param [in] awmLogContext Raw synthesis.awm_log_path_file value.
				 * @param [in] awmLogLocalPathFileName Local synthesis.awm_log_path_file path.
				 * @param [in] awmLogRemotePathFileName Remote synthesis.awm_log_path_file path.
				 */
				Synthesis(
					const QString& shContext = QString(),
					const QString& shLocalPathFileName = QString(),
					const QString& shRemotePathFileName = QString(),
					const QString& awmLogContext = QString(),
					const QString& awmLogLocalPathFileName = QString(),
					const QString& awmLogRemotePathFileName = QString());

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
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
