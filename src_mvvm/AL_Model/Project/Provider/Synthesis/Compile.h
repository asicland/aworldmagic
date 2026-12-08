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
				class Compile : public QObject
				{
					Q_OBJECT

				private:
					QSharedPointer<ModelSet> _ModelSet;
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

				public:
					explicit Compile(QSharedPointer<ModelSet> modelSet, QObject* parent);

				private:
					void slotCompile_func_V0();
					void slotCompile_func_V1();

				private slots:
					void slotCompile();
				};
			}
		}
	}
}
