#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/ModelSet.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Synthesis
			{
				class Elaborate : public QObject
				{
					Q_OBJECT

				private:
					QSharedPointer<ModelSet> _ModelSet;
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

				public:
					explicit Elaborate(QSharedPointer<ModelSet> modelSet, QObject* parent);
					
				private slots:
					void slotElaborate();
				};
			}
		}
	}
}
