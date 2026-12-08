#pragma once

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <UI_View/DockWidget/RightToolBar/SimulationTestCaseRegression.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class SimulationTestCaseRegression : public Base
			{
				Q_OBJECT

			private:
				//SimulationTestCaseRegression_ = new AL_UI::SimulationTestCaseRegression(libraryHandler_, connectionDock_);
				QSharedPointer<UI_View::DockWidget::RightToolBar::SimulationTestCaseRegression> _Widget;

				friend class Base;
			private:
				SimulationTestCaseRegression(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			private slots:
				
			};
		}

	}
}