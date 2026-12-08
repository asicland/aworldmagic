#pragma once

#include <UI/Common/ConfigurationEditor/ConfigurationEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class ConfigurationDetail : public Base
			{
				Q_OBJECT

			private:
				QSharedPointer<AL_UI::ConfigurationEditor> _Widget;

				friend class Base;
			private:
				ConfigurationDetail(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			private slots:
				// Changed: 15.10.2026 — isSenderMainWindow skips the immediate repaint. The main window is already active.
				// Changed: 15.10.2026 — Document is the current tab from signalWindowsDesignTabDocumentChanged, including a tear-off board.
				void slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow);
			};
		}

	}
}