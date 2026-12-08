#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/Provider/Simulation/Base_simul.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				class MakeTestBench : public Base
				{
					Q_OBJECT

				private:
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

				public:
					explicit MakeTestBench(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);
					
				private slots:
					// Changed: 08.12.2026 — generateVerilog replaces the Legacy flag.
					// Changed: 18.11.2026 — Accept selected view, Legacy flag, and timestamp.
					/*!
					 * Start Make TestBench for the selected system component.
					 *
					 * @param [in] systemVlnv System component VLNV.
					 * @param [in] selectedView View name from Select Design View. Empty when that card was not used.
					 * @param [in] generateVerilog True when Generate Verilog was checked.
					 * @param [in] dateTime Timestamp captured when Make TestBench was requested.
					 */
					void slotMakeTestBench(
						const VLNV& systemVlnv,
						const QString& selectedView,
						bool generateVerilog,
						const QDateTime& dateTime);
					void slotMakeTestBenchUserEditThisFile(const QString& localPathFileNamee, int lineNo, int columnNo);

					/*!
					 * Delete each named remote test-bench directory.
					 * Added: 20.11.2026
					 *
					 * Each name is removed by TestBench::Delete. That method writes
					 * success and failure to the Make TestBench log.
					 *
					 * @param [in] testBenchNames Child directory names to delete.
					 */
					void slotDeleteTestBench(const QStringList& testBenchNames);
				};
			}
		}
	}
}
