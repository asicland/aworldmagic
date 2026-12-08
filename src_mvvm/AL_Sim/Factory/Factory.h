#pragma once

#include <AL_Sim/Config/Loader/Base.h>
#include <AL_Sim/TestCase/Loader/Base.h>

namespace AL_Sim
{
	class AL_SIM_EXPORT Factory
	{
	public:
		// Changed: 16.11.2026 — Also forward the five remote repo roots. Linux ignores them.
		// Changed: 16.11.2026 — Return AL_Sim::Config::Loader::Base from the moved loader headers.
		// Changed: 16.11.2026 — repoAwmDir is the REPO_AWM root passed to the loader.
		// Changed: 16.11.2026 — The loader reads nested test_case and make_tb objects.
		/*!
		 * Create a JSON simulation config loader.
		 * Added: 14.11.2026
		 *
		 * The returned object is Config::Loader::Json. The caller owns it.
		 *
		 * @param [in] simCfgJsonPath Absolute path of awm.sim_cfg.json.
		 * @param [in] repoDesignDir Absolute REPO_DESIGN root.
		 * @param [in] repoSimDir Absolute REPO_SIM root.
		 * @param [in] repoImplDir Absolute REPO_IMPL root.
		 * @param [in] repoToolDir Absolute REPO_TOOL root.
		 * @param [in] repoAwmDir Absolute local REPO_AWM root.
		 * @param [in] remoteRepoDesignDir Absolute remote REPO_DESIGN root. Ignored on Linux.
		 * @param [in] remoteRepoSimDir Absolute remote REPO_SIM root. Ignored on Linux.
		 * @param [in] remoteRepoImplDir Absolute remote REPO_IMPL root. Ignored on Linux.
		 * @param [in] remoteRepoToolDir Absolute remote REPO_TOOL root. Ignored on Linux.
		 * @param [in] remoteRepoAwmDir Absolute remote REPO_AWM root. Ignored on Linux.
		 * @return Loader that reads test_case and test_bench from that JSON file.
		 */
		static QSharedPointer<Config::Loader::Base> CreateConfigLoader(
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

		// Changed: 16.11.2026 — Returns TestCase::Loader::Base and takes the resolved testcase directory.
		// Changed: 14.11.2026 — The returned loader exposes its rows through GetItemList().
		/*!
		 * Create a test_case.xml loader.
		 * Added: 14.11.2026
		 *
		 * The returned object is TestCase::Loader::Xml. The caller owns it.
		 * A missing or invalid file yields an empty item list.
		 * Each row's absolute path is testCaseDirectory plus the testcase name.
		 *
		 * @param [in] testCaseXmlPath Absolute path of test_case.xml.
		 * @param [in] testCaseDirectory Absolute testcase directory from testcase_path. Empty stores an empty path on each row.
		 * @return Loader that reads Testcases rows from that XML file.
		 */
		static QSharedPointer<TestCase::Loader::Base> CreateTestCase(
			const QString& testCaseXmlPath,
			const QString& testCaseDirectory);
	};

}
