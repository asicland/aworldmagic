#pragma once

#include <UI/Help/HelpSystem/ContextHelpBrowser.h>
#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class ContextHelp : public Base
			{
				Q_OBJECT

			private:
				QSharedPointer<AL_UI::ContextHelpBrowser> _Widget;

				friend class Base;
			private:
				ContextHelp(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			};
		}

	}
}