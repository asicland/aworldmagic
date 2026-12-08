#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationTestCaseRegression.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			SimulationTestCaseRegression::SimulationTestCaseRegression(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Simulation TestCase Regression", modelMain, mainWnd, designTab)
			{

				
			}

			QSharedPointer<QWidget> SimulationTestCaseRegression::CreateWidget(QWidget *parent)
			{
				UI_View::DockWidget::RightToolBar::SimulationTestCaseRegression* widget =
					new UI_View::DockWidget::RightToolBar::SimulationTestCaseRegression(parent);
				_Widget.reset(widget);
				return _Widget;
			}


		} // end of 'namespace  RightToolBar'

	} // end of 'namespace DockWidget'

} // end of 'namespace AL_MainWindow'
