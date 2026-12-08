#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationTestCaseBuild.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			SimulationTestCaseBuild::SimulationTestCaseBuild(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Simulation TestCase Build", modelMain, mainWnd, designTab)
			{

				
			}

			QSharedPointer<QWidget> SimulationTestCaseBuild::CreateWidget(QWidget *parent)
			{
				UI_View::DockWidget::RightToolBar::SimulationTestCaseBuild* widget =
					new UI_View::DockWidget::RightToolBar::SimulationTestCaseBuild(parent);
				_Widget.reset(widget);
				return _Widget;
			}


		} // end of 'namespace  RightToolBar'

	} // end of 'namespace DockWidget'

} // end of 'namespace AL_MainWindow'
