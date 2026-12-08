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

				public:
					explicit make_syn(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				private slots:
					void slot_make_syn();
					/*!
					 * Linux-only: force-stop running synthesis via MassMgr::BreakAll.
					 * Added: 13.09.2026
					 */
					void slotBreak();
				};
			}
		}
	}
}
