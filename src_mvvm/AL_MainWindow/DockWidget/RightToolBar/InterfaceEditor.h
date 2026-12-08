#pragma once

#include <UI/Common/InterfaceEditor/InterfaceEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class InterfaceEditor : public Base
			{
				Q_OBJECT

			private:
				QSharedPointer<AL_UI::InterfaceEditor> _Widget;

				friend class Base;
			private:
				InterfaceEditor(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

			protected:
				QSharedPointer<QWidget> CreateWidget(QWidget *parent) override;

			private slots:
				void slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem);
				void slotDesignDiagramNotifyUserInterfaceSelected(QObject* diagram, QObject* inf);
				void slotDesignDiagramNotifyUserConnectionSelected(QObject* diagram, QObject* connection);

				// Changed: 15.10.2026 — isSenderMainWindow skips the immediate repaint. The main window is already active.
				// Changed: 15.10.2026 — Document is the current tab from signalWindowsDesignTabDocumentChanged, including a tear-off board.
				void slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow);
			};
		}

	}
}