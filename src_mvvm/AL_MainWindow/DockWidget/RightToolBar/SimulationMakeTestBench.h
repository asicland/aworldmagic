#pragma once

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <UI_View/DockWidget/RightToolBar/SimulationMakeTestBench.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class SimulationMakeTestBench : public Base
			{
				Q_OBJECT

			private:
				//SimulationMakeTestBench_ = new AL_UI::SimulationMakeTestBench(libraryHandler_, connectionDock_);
				QSharedPointer<UI_View::DockWidget::RightToolBar::SimulationMakeTestBench> _Widget;

				friend class Base;
			private:
				SimulationMakeTestBench(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			private slots:
				
			};
		}

	}
}