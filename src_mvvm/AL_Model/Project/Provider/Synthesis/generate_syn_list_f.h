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
				 * Generate Verilog List for synthesis from a chip view.
				 * Changed: 15.12.2026 — Writes awm_gen verilog list via ViewFileList FromView.
				 * Added: 13.09.2026
				 *
				 * Chip VLNV and view come from Select Design View for Synthesis.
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
					/*!
					 * Write the synthesis Verilog list for the selected chip view.
					 * Changed: 15.12.2026 — Takes chip VLNV and view; calls FromView.
					 */
					void slot_generate_syn_list_f(const VLNV& chipVlnv, const QString& selectedView);
					void slot_GenerateFinished();
				};
			}
		}
	}
}
