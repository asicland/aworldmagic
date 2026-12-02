#pragma once

#include <AL_Comm/Props/Project/Default.h>

namespace AL_Comm
{
	namespace Props
	{
		namespace Project
		{
			class AL_COMM_EXPORT Default_sim : public Base
			{
			private:
				QString _Root;
				QString _sim;
				QString _sim__test_case_xml;

				QString _source;
				QString _source_testcase;

			public:
				Default_sim(QSharedPointer<Default const> defaultObj);

				const QString& Dir() const override final;
				const QString& sim() const;
				const QString& sim__testcase_xml() const;

				const QString& source() const;
				const QString& source_testcase() const;
				QString source_testcase(const QString& tcName) const;

				/*!
				 * True when Make TestBench syncs AWM files to the server.
				 * Added: 20.11.2026
				 *
				 * Windows only. A missing user-ini key stays on.
				 * Key: Simulation/MakeTestBenchOption/SyncAwmFile.
				 *
				 * @return True when the AWM file sync option is on.
				 */
				static bool Get_MakeTbOption_SyncAwmFile();

				/*!
				 * Store whether Make TestBench syncs AWM files to the server.
				 * Added: 20.11.2026
				 *
				 * Writes Simulation/MakeTestBenchOption/SyncAwmFile and flushes the user ini.
				 *
				 * @param [in] enabled True queues AWM files before Make TestBench.
				 */
				static void Set_MakeTbOption_SyncAwmFile(bool enabled);

				/*!
				 * True when Make TestBench syncs Design files to the server.
				 * Added: 20.11.2026
				 *
				 * Windows only. A missing user-ini key stays on.
				 * Key: Simulation/MakeTestBenchOption/SyncDesignFile.
				 *
				 * @return True when the Design file sync option is on.
				 */
				static bool Get_MakeTbOption_SyncDesignFile();

				/*!
				 * Store whether Make TestBench syncs Design files to the server.
				 * Added: 20.11.2026
				 *
				 * Writes Simulation/MakeTestBenchOption/SyncDesignFile and flushes the user ini.
				 *
				 * @param [in] enabled True queues Design files before Make TestBench.
				 */
				static void Set_MakeTbOption_SyncDesignFile(bool enabled);

				/*!
				 * True when Make TestBench syncs Simulation files to the server.
				 * Added: 20.11.2026
				 *
				 * Windows only. A missing user-ini key stays on.
				 * Key: Simulation/MakeTestBenchOption/SyncSimFile.
				 *
				 * @return True when the Simulation file sync option is on.
				 */
				static bool Get_MakeTbOption_SyncSimFile();

				/*!
				 * Store whether Make TestBench syncs Simulation files to the server.
				 * Added: 20.11.2026
				 *
				 * Writes Simulation/MakeTestBenchOption/SyncSimFile and flushes the user ini.
				 *
				 * @param [in] enabled True queues Simulation files before Make TestBench.
				 */
				static void Set_MakeTbOption_SyncSimFile(bool enabled);

				/*!
				 * True when Make TestBench syncs Tool files to the server.
				 * Added: 20.11.2026
				 *
				 * Windows only. A missing user-ini key stays on.
				 * Key: Simulation/MakeTestBenchOption/SyncToolFile.
				 *
				 * @return True when the Tool file sync option is on.
				 */
				static bool Get_MakeTbOption_SyncToolFile();

				/*!
				 * Store whether Make TestBench syncs Tool files to the server.
				 * Added: 20.11.2026
				 *
				 * Writes Simulation/MakeTestBenchOption/SyncToolFile and flushes the user ini.
				 *
				 * @param [in] enabled True queues Tool files before Make TestBench.
				 */
				static void Set_MakeTbOption_SyncToolFile(bool enabled);
			};

		}; // end of 'namespace Project'
	}; // end of 'namespace Props'
}; // end of 'namespace AL_Comm'
