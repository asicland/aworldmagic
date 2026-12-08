#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Model/Project/ModelSet.h>
#include <AL_Model/Project/Provider/Simulation/Base_simul.h>

namespace AL_Model
{
	namespace Project
	{
		namespace Provider
		{
			namespace Simulation
			{
				class TestCaseRegression : public Base
				{
					Q_OBJECT

				private:
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

				public:
					explicit TestCaseRegression(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);

				private slots:
					// Changed: 19.11.2026 — testBenchName is the bench chosen in the regression card.
					void slotTestCaseRegression(const QStringList& tcNameList, const QString& testBenchName, const VLNV& simulVlnv);
					// Changed: 19.11.2026 — Regression All and Regression Current slots are hidden.
					//void slotTestCaseRegressionAll(const VLNV& simulVlnv);
					//void slotTestCaseRegressionCurrent();
					void slotBreak();
				};
			}
		}
	}
}
