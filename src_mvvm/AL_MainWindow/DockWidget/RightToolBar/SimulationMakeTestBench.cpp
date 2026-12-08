#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationMakeTestBench.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			SimulationMakeTestBench::SimulationMakeTestBench(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Simulation Make TestBench", modelMain, mainWnd, designTab)
			{

				
			}

			QSharedPointer<QWidget> SimulationMakeTestBench::CreateWidget(QWidget *parent)
			{
				UI_View::DockWidget::RightToolBar::SimulationMakeTestBench* widget =
					new UI_View::DockWidget::RightToolBar::SimulationMakeTestBench(parent);
				_Widget.reset(widget);
				return _Widget;
			}


		} // end of 'namespace  RightToolBar'

	} // end of 'namespace DockWidget'

} // end of 'namespace AL_MainWindow'
