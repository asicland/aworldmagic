#include <AL_Sim/BuildOptions.h>

#include <AL_Sim/Config/Loader/Json.h>
#include <AL_Sim/Factory/Factory.h>
#include <AL_Sim/TestCase/Loader/Xml.h>

namespace AL_Sim
{
	//-----
	// Function: Factory::CreateConfigLoader()
	// Changed: 16.11.2026 — Forward the remote repo roots to Config::Loader::Json.
	// Changed: 16.11.2026 — Construct AL_Sim::Config::Loader::Json and return Config::Loader::Base.
	// Changed: 16.11.2026 — Forward the REPO_AWM root to ConfigLoader::Json.
	// Date: 14.11.2026
	// Returns a JSON loader as the abstract ConfigLoader::Base.
	//-----
	QSharedPointer<Config::Loader::Base> Factory::CreateConfigLoader(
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
		const QString& remoteRepoAwmDir)
	{
		return QSharedPointer<Config::Loader::Base>(new Config::Loader::Json(
			simCfgJsonPath,
			repoDesignDir,
			repoSimDir,
			repoImplDir,
			repoToolDir,
			repoAwmDir,
			remoteRepoDesignDir,
			remoteRepoSimDir,
			remoteRepoImplDir,
			remoteRepoToolDir,
			remoteRepoAwmDir));
	}

	//-----
	// Function: Factory::CreateTestCase()
	// Changed: 16.11.2026 — Return TestCase::Loader::Xml and pass the testcase directory through.
	// Date: 14.11.2026
	// Returns an XML testcase list as the abstract TestCase::Loader::Base.
	//-----
	QSharedPointer<TestCase::Loader::Base> Factory::CreateTestCase(
		const QString& testCaseXmlPath,
		const QString& testCaseDirectory)
	{
		return QSharedPointer<TestCase::Loader::Base>(new TestCase::Loader::Xml(testCaseXmlPath, testCaseDirectory));
	}

}
