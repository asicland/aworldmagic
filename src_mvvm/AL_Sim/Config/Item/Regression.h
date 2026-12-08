#pragma once

namespace AL_Sim
{
	namespace Config
	{
		namespace Item
		{
			// Changed: 19.11.2026 — ${AWM_TIME_HHmmss} stays in the returned string for the remote shell.
			// ss is the two-digit second.
			/*!
			 * Raw and resolved paths of the regression script and log file.
			 * Added: 18.11.2026
			 *
			 * Context getters return the raw JSON string. Local and remote getters replace a
			 * leading $(REPO_*) or ${REPO_*}. On Linux the remote getters return the local
			 * paths. ${AWM_*} tokens, including ${AWM_TIME_HHmmss}, stay in the returned string.
			 */
			class AL_SIM_EXPORT Regression
			{
			public:
				/*!
				 * Store the raw and resolved regression script and log file paths.
				 * Added: 18.11.2026
				 *
				 * Empty strings are kept. On Linux the remote arguments are stored but
				 * the remote getters return the local paths. Context strings are the raw
				 * JSON values.
				 *
				 * @param [in] shContext Raw regression.sh_path_file value.
				 * @param [in] shLocalPathFileName Local regression.sh_path_file path.
				 * @param [in] shRemotePathFileName Remote regression.sh_path_file path.
				 * @param [in] awmLogContext Raw regression.awm_log_path_file value.
				 * @param [in] awmLogLocalPathFileName Local regression.awm_log_path_file path.
				 * @param [in] awmLogRemotePathFileName Remote regression.awm_log_path_file path.
				 */
				Regression(
					const QString& shContext = QString(),
					const QString& shLocalPathFileName = QString(),
					const QString& shRemotePathFileName = QString(),
					const QString& awmLogContext = QString(),
					const QString& awmLogLocalPathFileName = QString(),
					const QString& awmLogRemotePathFileName = QString());

			public:
				//regression.sh_path_file
				/*!
				 * Raw regression script path.
				 * Added: 18.11.2026
				 *
				 * @return regression.sh_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetShContext() const;

				/*!
				 * Local regression script path.
				 * Added: 18.11.2026
				 *
				 * @return regression.sh_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetShLocalPathFileName() const;

				/*!
				 * Remote regression script path.
				 * Added: 18.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return regression.sh_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetShRemotePathFileName() const;

				/*!
				 * Mutable local regression script path stored from regression.sh_path_file.
				 * Added: 18.11.2026
				 *
				 * The JSON loader writes this string. Repo tokens are already resolved.
				 *
				 * @return Stored local script path.
				 */
				QString& StoredShLocalPathFileName();

				//regression.awm_log_path_file
				/*!
				 * Raw regression log file path.
				 * Added: 18.11.2026
				 *
				 * @return regression.awm_log_path_file as written. ${REPO_*} stays. Empty when the key is missing.
				 */
				QString GetAwmLogContext() const;

				/*!
				 * Local regression log file path.
				 * Added: 18.11.2026
				 *
				 * @return regression.awm_log_path_file with the local repo root. Empty when the key is missing.
				 */
				QString GetAwmLogLocalPathFileName() const;

				/*!
				 * Remote regression log file path.
				 * Added: 18.11.2026
				 *
				 * On Linux this is the local path.
				 *
				 * @return regression.awm_log_path_file with the remote repo root, or the local path on Linux.
				 */
				QString GetAwmLogRemotePathFileName() const;

			private:
				//! Raw regression.sh_path_file value. Added: 18.11.2026
				QString _ShContext;

				//! Local path from regression.sh_path_file. Added: 18.11.2026
				QString _ShLocalPathFileName;

				//! Remote path from regression.sh_path_file. Unused on Linux. Added: 18.11.2026
				QString _ShRemotePathFileName;

				//! Raw regression.awm_log_path_file value. Added: 18.11.2026
				QString _AwmLogContext;

				//! Local file from regression.awm_log_path_file. Added: 18.11.2026
				QString _AwmLogLocalPathFileName;

				//! Remote file from regression.awm_log_path_file. Unused on Linux. Added: 18.11.2026
				QString _AwmLogRemotePathFileName;
			};

		}; // end of 'namespace Item'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
