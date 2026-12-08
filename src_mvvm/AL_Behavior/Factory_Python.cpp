#include <AL_Behavior/BuildOptions.h>

#include <AL_Behavior/Factory.h>
#include <AL_Behavior/Python/CreateProject.h>
#include <AL_Behavior/Python/CreateProjectDesign.h>
#include <AL_Behavior/Python/TestPython.h>
//#include <AL_Behavior/Python/RunSimulation.h>
#include <AL_Behavior/Python/Simulation/Compile_py.h>
#include <AL_Behavior/Python/Simulation/MakeTestBench_py.h>
#include <AL_Behavior/Python/Simulation/SyncRemoteProject.h>
#include <AL_Behavior/Python/Simulation/Run.h>
#include <AL_Behavior/Python/Simulation/BuildAndRunTestCase.h>

#include <AL_Behavior/Python/GlobalLibraray/NewBus.h>

namespace AL_Behavior
{
	namespace Python
	{
		static QList<QSharedPointer<AL_Interface::BehaviorPython>> _BehaviorPythonList;

		QSharedPointer<AL_Interface::BehaviorPython> Factory::CreateProject(const QString& prjName, const QString& designName, const QString verString, ECpuType cpuType)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::CreateProject(prjName, designName, verString, cpuType));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::CreateProjectDesign(const VLNV& vlnv)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::CreateProjectDesign(vlnv));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::TestPython()
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::TestPython());
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::GlobalLibraryNewBus(const VLNV& vlnv)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::GlobalLibrary::NewBus(vlnv));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		/*QSharedPointer<AL_Interface::BehaviorPython> Factory::RunSimulation(const QString& prjPathName, const VLNV& vlnv)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::RunSimulation(prjPathName, vlnv));
			_BehaviorPythonList.append(obj);
			return obj;
		}*/

		QSharedPointer<AL_Interface::BehaviorPython> Factory::Simulation_Compile(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::Simulation::Compile(prjPathName, vlnv, tcNameList));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::SimulationBuildAndRunTestCase(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::Simulation::BuildAndRunTestCase(prjPathName, vlnv, tcNameList));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::Simulation_Run(const QString& prjPathName, const VLNV& vlnv, const QStringList tcNameList)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::Simulation::Run(prjPathName, vlnv, tcNameList));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::SimulationMakeTestBench(const QString& prjPathName, const VLNV& vlnv)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::Simulation::MakeTestBench(prjPathName, vlnv));
			_BehaviorPythonList.append(obj);
			return obj;
		}

		QSharedPointer<AL_Interface::BehaviorPython> Factory::SimulationSyncRemoteProject(const QString& prjPathName, const VLNV& vlnv)
		{
			QSharedPointer<AL_Interface::BehaviorPython> obj(new AL_Behavior::Python::Simulation::SyncRemoteProject(prjPathName, vlnv));
			_BehaviorPythonList.append(obj);
			return obj;
		}

	} // end of 'namespace Python'

} // end of 'namespace AL_Behavior'
 


