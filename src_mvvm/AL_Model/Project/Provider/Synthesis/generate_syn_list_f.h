#pragma once

#include <AL_Model/Project/Provider/Synthesis/Base_syn.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				/*!
				 * Demo Generate Verilog List: write synthesis/f_list/system_rtl.f only.
				 * Added: 13.09.2026
				 *
				 * Must not feed Run Synthesis (analyze/system_rtl.f is separate).
				 */
				class generate_syn_list_f : public Base
				{
					Q_OBJECT

				private:
					//! Concurrent write completion watcher. Added: 13.09.2026
					QScopedPointer<QFutureWatcher<QString>> _FutureWatcher;

					/*!
					 * Log every Project Design and Project Library VLNV to the work log.
					 * Added: 13.09.2026
					 */
					void LogProjectDesignAndLibraryVlnvs();

				public:
					explicit generate_syn_list_f(
						QSharedPointer<AL_Model::Project::ModelSet> modelSet,
						QObject* parent);

				private slots:
					void slot_generate_syn_list_f();
					void slot_GenerateFinished();
				};
			}
		}
	}
}
