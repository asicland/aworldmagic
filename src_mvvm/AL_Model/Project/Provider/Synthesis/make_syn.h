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
				class make_syn : public Base
				{
					Q_OBJECT
					
				private:
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

					/*!
					 * Write list files, sync on Windows, and run remote make_syn with the command.
					 * Changed: 15.12.2026 — Takes chip VLNV and view for ViewFileList syn_list.f.
					 * Added: 15.12.2026
					 *
					 * Shared by make all and make only menu slots. Exports AWM_SYNTHESIS_COMMAND.
					 *
					 * @param [in] chipVlnv Chip component from Select Design View.
					 * @param [in] selectedView Chip view name from Select Design View.
					 * @param [in] synthesisCommand Make target string such as "make syn".
					 */
					void RunSynthesisCommand(
						const VLNV& chipVlnv,
						const QString& selectedView,
						const QString& synthesisCommand);

				public:
					explicit make_syn(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				private slots:
					/*!
					 * Linux-only: force-stop running synthesis via MassMgr::BreakAll.
					 * Added: 13.09.2026
					 */
					void slotBreak();
					/*!
					 * Run Synthesis / make syn.
					 * Changed: 15.12.2026 — Renamed from slot_make_syn; takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSyn(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make all.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeAll(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make sdc_prep.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSdcPrep(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make sdc_audit.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSdcAudit(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make sdc_lift.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSdcLift(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make sdc_all.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSdcAll(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make vc_sdc.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeVcSdc(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make sta.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeSta(const VLNV& chipVlnv, const QString& selectedView);
					/*!
					 * Run Synthesis / make only / make vc_static.
					 * Changed: 15.12.2026 — Takes chip VLNV and view.
					 * Added: 15.12.2026
					 */
					void slotMakeVcStatic(const VLNV& chipVlnv, const QString& selectedView);
				};
			}
		}
	}
}
