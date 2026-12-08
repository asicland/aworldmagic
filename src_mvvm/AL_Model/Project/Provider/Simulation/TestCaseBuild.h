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
				class TestCaseBuild : public Base
				{
					Q_OBJECT

				private:
					QScopedPointer<QFutureWatcher<void>> _FutrueWatcher;

				public:
					explicit TestCaseBuild(QSharedPointer<AL_Model::Project::ModelSet> modelSet, QObject* parent);
				
				private slots:
					void slotTestCaseBuild(const QStringList& tcNameList, const VLNV& simulVlnv);
					void slotTestCaseBuildAll(const VLNV& simulVlnv);
					void slotTestCaseBuildCurrent();
					void slotTestCaseBuildUserEditThisFile(const QString& tcName, const QString& fileName, int lineNo, int columnNo);
				};
			}
		}
	}
}
