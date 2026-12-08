#pragma once

#include <AL_Behavior/BuildOptionsH.h>
#include <AL_Sim/Header.h>

namespace AL_Behavior
{
    namespace Client
    {
        namespace Utils
        {
            // Changed: 20.11.2026 — Delete removes one remote child directory by exact name.
            /*!
             * Remote test-bench directory listing and delete.
             * Added: 19.11.2026
             *
             * List reads the simulation test-bench config item and returns the remote
             * child directory names that match test_bench.tb_name.
             * Delete removes one immediate child directory by exact name.
             */
            class AL_BEHAVIOR_EXPORT TestBench
            {
            public:
                TestBench() = delete;

                // Changed: 27.11.2026 — toolServer supplies the TCP address and port.
                /*!
                 * List remote test-bench directories that match the raw tb_name template.
                 * Added: 19.11.2026
                 *
                 * Reads GetTBRemotePath() and GetTBNameContext() from configItemTestBench,
                 * asks the remote server for child directories, and keeps names that match
                 * the template. A null item, an empty or unresolved path, an empty name
                 * template, or a failed remote command returns an empty list.
                 *
                 * @param [in] configItemTestBench Simulation test_bench item for the open project.
                 * @param [in] toolServer Loaded tool_server item. A null item uses the soc_awm host.
                 * @return Matching directory names. Empty when nothing matches or the lookup cannot run.
                 */
                static QStringList List(
                    QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                // Changed: 27.11.2026 — toolServer supplies the TCP address and port.
                // Changed: 21.11.2026 — A missing remote directory returns an empty list.
                // find stderr is discarded, so "No such file or directory" is not a name.
                /*!
                 * List every immediate child directory under the test-bench remote path.
                 * Added: 20.11.2026
                 *
                 * Reads GetTBRemotePath() from configItemTestBench and asks the remote
                 * server for child directories. A null item, an empty or unresolved path,
                 * a missing directory, or a failed remote command returns an empty list.
                 *
                 * @param [in] configItemTestBench Simulation test_bench item for the open project.
                 * @param [in] toolServer Loaded tool_server item. A null item uses the soc_awm host.
                 * @return Child directory names. Empty when the path has none or the lookup cannot run.
                 */
                static QStringList ListEx1(
                    QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);

                // Changed: 27.11.2026 — toolServer supplies the TCP address and port.
                /*!
                 * Delete one remote test-bench directory by exact child name.
                 * Added: 20.11.2026
                 *
                 * Reads GetTBRemotePath() from configItemTestBench, requires testBenchName
                 * to be an immediate child from ListEx1, and removes that directory on the
                 * remote server. A null item, an empty or unsafe name, an unresolved path,
                 * a name that is not a child, or a failed remote command returns false.
                 * Success and failure are written to the log window.
                 *
                 * @param [in] configItemTestBench Simulation test_bench item for the open project.
                 * @param [in] testBenchName Child directory name to delete.
                 * @param [in] toolServer Loaded tool_server item. A null item uses the soc_awm host.
                 * @return True when the remote directory was removed.
                 */
                static bool Delete(
                    QSharedPointer<AL_Sim::Config::Item::TestBench> configItemTestBench,
                    const QString& testBenchName,
                    QSharedPointer<AL_Sim::Config::Item::ToolServer> toolServer);
            };

        } // end of 'namespace Utils'
    } // end of 'namespace Client'
} // end of 'namespace AL_Behavior'
