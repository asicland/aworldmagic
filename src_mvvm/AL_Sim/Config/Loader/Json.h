#pragma once

#include <AL_Sim/Config/Loader/Base.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Loader
		{
			class AL_SIM_EXPORT Json : public Base
			{
			public:
				// Changed: 27.11.2026 — Store tool_server.type and tool_server.remote.server_*.
				// local becomes Local_Win or Local_Linux. A missing type stays Remote.
				// Changed: 27.11.2026 — Store tool_server.remote_server_prject_root_path and rebuild
				// remote project roots before Windows remote path resolution. A missing path stays empty.
				// Changed: 23.11.2026 — Read tool-server.remote on Windows and Linux.
				// A missing or non-bool stays true. Other keys still use the plain name, then key-win or key-linux.
				// Changed: 23.11.2026 — Linux always stores remote-server disabled true.
				// Windows reads only remote-server.disabled-win. A missing or non-bool stays false.
				// Other keys still use the plain name, then key-win or key-linux.
				// Changed: 23.11.2026 — Each key is read as the plain name, then key-win or
				// key-linux when that name is absent. disabled uses the same rule.
				// Changed: 23.11.2026 — Read remote-server["os.windows"] on Windows and
				// remote-server["os.linux"] on Linux. A missing or non-bool disabled stays
				// false on Windows and true on Linux. disabled-note is ignored.
				// Changed: 14.12.2026 — Read synthesis.awm_gen_file_path, awm_gen_file_sdc_list, and
				// awm_gen_file_verilog_list. #{...} in the list paths is expanded before the repo prefix.
				// Context strings stay raw.
				// Changed: 18.11.2026 — Read regression.sh_path_file and awm_log_path_file.
				// Context strings stay raw. A missing key leaves only that field empty.
				// Changed: 18.11.2026 — Read test_bench.sh_path_file, awm_log_path_file, tb_path,
				// tb_name, sim_rtl_flist_path, and sim_rtl_flist_name. Context strings stay raw.
				// #{...} in sim_rtl_flist_path is expanded before the repo prefix is resolved.
				// Changed: 18.11.2026 — Getters do not replace date, time, or test-bench tokens.
				// Changed: 18.11.2026 — Also resolve test_bench sim_rtl.f. #{dotted.key} stays raw until repo prefix resolution.
				// Changed: 18.11.2026 — Stored test_bench.path keeps date and time tokens. Getters replace them.
				// Changed: 18.11.2026 — Also resolve test_bench.path into Item::TestBench.
				// Changed: 17.11.2026 — Also resolve test_case.regression_sh_file, regression_log_path,
				// and regression_log_file_name into Item::TestCase.
				// Changed: 17.11.2026 — Also resolve test_case.tc_build_sh_file, tc_build_log_path,
				// and tc_build_log_file_name into Item::TestCase.
				// Changed: 17.11.2026 — Resolve test_bench.log_path and test_bench.log_file_name into Item::TestBench.
				// Changed: 17.11.2026 — Also resolve test_bench.log_file into Item::TestBench.
				// Changed: 16.11.2026 — Also take remote roots and store Config::Item::TestCase and TestBench.
				// Changed: 16.11.2026 — repoAwmDir resolves ${REPO_AWM} in test_bench.sh_file.
				// Changed: 16.11.2026 — Read nested test_case and test_bench objects.
				// Changed: 16.11.2026 — Also reads testcase_path. Each key is resolved on its own.
				/*!
				 * Read test_case and test_bench from awm.sim_cfg.json and resolve repo macros.
				 * Added: 14.11.2026
				 *
				 * test_case.xml_file, test_case.source_path, test_case.tc_build_sh_file,
				 * test_case.tc_build_log_path, test_case.tc_build_log_file_name,
				 * test_case.regression_sh_file, test_case.regression_log_path,
				 * test_case.regression_log_file_name, test_bench.sh_path_file,
				 * test_bench.awm_log_path_file, test_bench.tb_path, test_bench.tb_name,
				 * test_bench.sim_rtl_flist_path, test_bench.sim_rtl_flist_name,
				 * regression.sh_path_file, regression.awm_log_path_file,
				 * synthesis.sh_path_file, synthesis.awm_log_path_file,
				 * synthesis.awm_gen_file_path, synthesis.awm_gen_file_sdc_list, and
				 * synthesis.awm_gen_file_verilog_list are
				 * resolved independently. #{dotted.key} in sim_rtl_flist_path and in the
				 * synthesis list paths is replaced
				 * with that raw JSON string. The context strings stay raw. ${AWM_TEST_BENCH},
				 * ${AWM_DATE_*}, and ${AWM_TIME_*} stay in the stored strings. GetTBName()
				 * replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm}.
				 * $(REPO_*) and ${REPO_*} prefixes use the caller-supplied roots.
				 * Remote roots are ignored on Linux. A missing file, invalid JSON, or empty
				 * matching root leaves that path empty. A missing key leaves only that field empty.
				 *
				 * @param [in] simCfgJsonPath Absolute path of awm.sim_cfg.json.
				 * @param [in] repoDesignDir Absolute local REPO_DESIGN root.
				 * @param [in] repoSimDir Absolute local REPO_SIM root.
				 * @param [in] repoImplDir Absolute local REPO_IMPL root.
				 * @param [in] repoToolDir Absolute local REPO_TOOL root.
				 * @param [in] repoAwmDir Absolute local REPO_AWM root.
				 * @param [in] remoteRepoDesignDir Absolute remote REPO_DESIGN root. Ignored on Linux.
				 * @param [in] remoteRepoSimDir Absolute remote REPO_SIM root. Ignored on Linux.
				 * @param [in] remoteRepoImplDir Absolute remote REPO_IMPL root. Ignored on Linux.
				 * @param [in] remoteRepoToolDir Absolute remote REPO_TOOL root. Ignored on Linux.
				 * @param [in] remoteRepoAwmDir Absolute remote REPO_AWM root. Ignored on Linux.
				 */
				Json(
					const QString& simCfgJsonPath,
					const QString& repoDesignDir,
					const QString& repoSimDir,
					const QString& repoImplDir,
					const QString& repoToolDir,
					const QString& repoAwmDir,
					const QString& remoteRepoDesignDir,
					const QString& remoteRepoSimDir,
					const QString& remoteRepoImplDir,
					const QString& remoteRepoToolDir,
					const QString& remoteRepoAwmDir);

				QString& GetTestCaseXmlFileName() override;

				QString& GetTestCasePath() override;

				// Changed: 18.11.2026 — The JSON key is test_bench.sh_path_file.
				/*!
				 * Script path stored from test_bench.sh_path_file.
				 * Added: 16.11.2026
				 *
				 * @return Stored local path. Empty when that key cannot be read.
				 */
				QString& GetMakeTbShFile() override;

				const Item::TestCase& GetTestCase() const override;

				const Item::TestBench& GetTestBench() const override;

				/*!
				 * Regression script and log paths loaded from regression in awm.sim_cfg.json.
				 * Added: 18.11.2026
				 *
				 * @return Stored regression item. Paths are empty when the config cannot be read.
				 */
				const Item::Regression& GetRegression() const override;

				// Changed: 14.12.2026 — Also holds awm_gen_file_path, awm_gen_file_sdc_list, and
				// awm_gen_file_verilog_list. List contexts keep #{...}.
				/*!
				 * Synthesis script, log, and generated-list paths loaded from synthesis in awm.sim_cfg.json.
				 * Added: 24.11.2026
				 *
				 * awm_gen_file_sdc_list and awm_gen_file_verilog_list expand #{...} before the
				 * repo prefix is resolved. Those context strings stay raw.
				 *
				 * @return Stored synthesis item. Paths are empty when the config cannot be read.
				 */
				const Item::Synthesis& GetSynthesis() const override;

				// Changed: 27.11.2026 — Returns tool_server.type. A missing or unknown type stays Remote.
				// Changed: 23.11.2026 — Returns tool-server.remote. A missing bool stays true.
				/*!
				 * tool_server.type loaded from awm.sim_cfg.json.
				 * Added: 23.11.2026
				 *
				 * @return Stored tool-server item. type stays Remote when the config cannot be read.
				 */
				const Item::ToolServer& GetToolServer() const override;

			private:
				// Changed: 17.11.2026 — Also holds regression_sh_file, regression_log_path, and regression_log_file_name.
				// Changed: 17.11.2026 — Also holds tc_build_sh_file, tc_build_log_path, and tc_build_log_file_name.
				//! Testcase XML and source paths from test_case. Empty when the config cannot be read. Added: 16.11.2026
				Item::TestCase _TestCase;

				// Changed: 18.11.2026 — Holds raw context plus local and remote paths for
				// sh_path_file, awm_log_path_file, tb_path, tb_name, sim_rtl_flist_path,
				// and sim_rtl_flist_name.
				// Changed: 18.11.2026 — Also holds local and remote test_bench sim_rtl.f paths.
				// Changed: 18.11.2026 — Also holds local and remote test_bench.path directories.
				// Changed: 17.11.2026 — Also holds test_bench.log_path and test_bench.log_file_name.
				// Changed: 17.11.2026 — Also holds the resolved test_bench.log_file paths.
				//! Make-testbench script paths from test_bench. Empty when the config cannot be read. Added: 16.11.2026
				Item::TestBench _TestBench;

				//! Regression script and log paths from regression. Empty when the config cannot be read. Added: 18.11.2026
				Item::Regression _Regression;

				// Changed: 14.12.2026 — Also holds awm_gen_file_path, awm_gen_file_sdc_list, and awm_gen_file_verilog_list.
				//! Synthesis script, log, and generated-list paths from synthesis. Empty when the config cannot be read. Added: 24.11.2026
				Item::Synthesis _Synthesis;

				// Changed: 23.11.2026 — Renamed from _RemoteServer. Holds tool-server.remote. Default is true.
				//! tool-server.remote. remote stays true until a JSON bool is read. Added: 23.11.2026
				Item::ToolServer _ToolServer;
			};

		}; // end of 'namespace Loader'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim'
