#pragma once

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <UI_View/DockWidget/RightToolBar/SimulationTestCaseBuild.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class SimulationTestCaseBuild : public Base
			{
				Q_OBJECT

			private:
				//SimulationTestCaseBuild_ = new AL_UI::SimulationTestCaseBuild(libraryHandler_, connectionDock_);
				QSharedPointer<UI_View::DockWidget::RightToolBar::SimulationTestCaseBuild> _Widget;

				friend class Base;
			private:
				SimulationTestCaseBuild(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			private slots:
				
			};
		}

	}
}