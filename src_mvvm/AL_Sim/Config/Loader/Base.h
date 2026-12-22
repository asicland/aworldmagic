#pragma once

#include <AL_Sim/Config/Item/ToolServer.h>
#include <AL_Sim/Config/Item/Synthesis.h>
#include <AL_Sim/Config/Item/Regression.h>
#include <AL_Sim/Config/Item/TestBench.h>
#include <AL_Sim/Config/Item/TestCase.h>

namespace AL_Sim
{
	namespace Config
	{
		namespace Loader
		{
			class AL_SIM_EXPORT Base
			{
			public:
				/*!
				 * Release a config loader through the abstract interface.
				 * Added: 14.11.2026
				 */
				virtual ~Base();

				/*!
				 * Absolute testcase XML path loaded from the simulation config.
				 * Added: 14.11.2026
				 *
				 * Empty when the config file, key, or repo root could not produce a path.
				 *
				 * @return Stored absolute path. The caller may replace the string.
				 */
				virtual QString& GetTestCaseXmlFileName() = 0;

				// Changed: 16.11.2026 — The JSON key is test_case.source_path.
				// Changed: 16.11.2026 — The JSON key is test_case.path, not testcase_path.
				/*!
				 * Absolute testcase directory loaded from test_case.source_path.
				 * Added: 16.11.2026
				 *
				 * Empty when the config file, key, or repo root could not produce a path.
				 * A missing test_case.xml_file does not clear this path.
				 *
				 * @return Stored absolute directory. The caller may replace the string.
				 */
				virtual QString& GetTestCasePath() = 0;

				// Changed: 18.11.2026 — The JSON key is test_bench.sh_path_file.
				// Changed: 16.11.2026 — The JSON key is test_bench.sh_file.
				/*!
				 * Make-testbench script path loaded from test_bench.sh_path_file.
				 * Added: 16.11.2026
				 *
				 * Empty when the config file, key, or repo root could not produce a path.
				 * A known REPO_DESIGN, REPO_SIM, REPO_IMPL, REPO_TOOL, or REPO_AWM prefix is resolved.
				 * Any other prefix is kept as written.
				 *
				 * @return Stored script path. The caller may replace the string.
				 */
				virtual QString& GetMakeTbShFile() = 0;

				/*!
				 * Testcase paths loaded from test_case in awm.sim_cfg.json.
				 * Added: 16.11.2026
				 *
				 * Local paths use the caller-supplied local roots. Remote paths use the
				 * remote roots. On Linux the remote getters return the local paths.
				 *
				 * @return Stored testcase item. Paths are empty when the config cannot be read.
				 */
				virtual const Item::TestCase& GetTestCase() const = 0;

				// Changed: 18.11.2026 — Keys are sh_path_file, awm_log_path_file, tb_path, tb_name,
				// sim_rtl_flist_path, and sim_rtl_flist_name. Context strings stay raw.
				// GetTBName replaces ${AWM_DATE_MMDD} and ${AWM_TIME_HHmm}.
				// Changed: 18.11.2026 — Getters return date, time, and test-bench tokens unchanged.
				// Changed: 18.11.2026 — The stored item also holds test_bench sim_rtl.f.
				// Changed: 18.11.2026 — Stored path still holds date and time tokens. Getters replace them from QDateTime.
				// Changed: 18.11.2026 — The stored item also holds test_bench.path.
				// Changed: 17.11.2026 — The stored item holds test_bench.log_path and test_bench.log_file_name.
				// Changed: 17.11.2026 — The stored item also holds test_bench.log_file paths.
				/*!
				 * Make-testbench script, log, and output paths loaded from test_bench in awm.sim_cfg.json.
				 * Added: 16.11.2026
				 *
				 * sh_path_file is the script. awm_log_path_file is the log file.
				 * tb_path is the parent directory and tb_name is the bench directory name.
				 * sim_rtl_flist_path and sim_rtl_flist_name form the RTL file list.
				 * #{dotted.key} in sim_rtl_flist_path is replaced before the repo prefix is resolved.
				 * The stored context keeps #{...}. ${AWM_TEST_BENCH} stays. ${AWM_DATE_MMDD} and
				 * ${AWM_TIME_HHmm} are replaced only by GetTBName(). On Linux the remote getters
				 * return the local paths.
				 *
				 * @return Stored testbench item. Paths are empty when the config cannot be read.
				 */
				virtual const Item::TestBench& GetTestBench() const = 0;

				/*!
				 * Regression script and log paths loaded from regression in awm.sim_cfg.json.
				 * Added: 18.11.2026
				 *
				 * sh_path_file is the script. awm_log_path_file is the log file.
				 * Context strings stay raw. On Linux the remote getters return the local paths.
				 *
				 * @return Stored regression item. Paths are empty when the config cannot be read.
				 */
				virtual const Item::Regression& GetRegression() const = 0;

				// Changed: 14.12.2026 — Also holds awm_gen_file_path, awm_gen_file_sdc_list, and
				// awm_gen_file_verilog_list. #{...} in the list paths is expanded before the repo prefix.
				/*!
				 * Synthesis script, log, and generated-list paths loaded from synthesis in awm.sim_cfg.json.
				 * Added: 24.11.2026
				 *
				 * sh_path_file is the script. awm_log_path_file is the log file.
				 * awm_gen_file_path is the generated-file directory. awm_gen_file_sdc_list and
				 * awm_gen_file_verilog_list are the list files. #{...} in those list paths is
				 * expanded before the repo prefix is resolved. Context strings stay raw.
				 * On Linux the remote getters return the local paths.
				 *
				 * @return Stored synthesis item. Paths are empty when the config cannot be read.
				 */
				virtual const Item::Synthesis& GetSynthesis() const = 0;

				// Changed: 23.11.2026 — Returns tool-server.remote. A missing or non-bool value stays true.
				// Changed: 23.11.2026 — Linux is always disabled. Windows reads only
				// remote-server.disabled-win. A missing or non-bool value stays false.
				// Changed: 23.11.2026 — Read disabled, then disabled-win or disabled-linux
				// when disabled is absent.
				/*!
				 * tool-server.remote loaded from awm.sim_cfg.json.
				 * Added: 23.11.2026
				 *
				 * Windows and Linux read tool-server.remote. A missing object, a missing key,
				 * or a non-bool stays true.
				 *
				 * @return Stored tool-server item.
				 */
				virtual const Item::ToolServer& GetToolServer() const = 0;

			}; // end of 'class AL_SIM_EXPORT Base'

		}; // end of 'namespace Loader'
	}; // end of 'namespace Config'
}; // end of 'namespace AL_Sim
