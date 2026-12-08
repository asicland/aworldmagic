#pragma once

#include <UI/Common/ConnectionEditor/ConnectionEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class ConnectionEditor : public Base
			{
				Q_OBJECT

			private:
				//connectionEditor_ = new AL_UI::ConnectionEditor(libraryHandler_, connectionDock_);
				QSharedPointer<AL_UI::ConnectionEditor> _Widget;

				friend class Base;
			private:
				ConnectionEditor(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab);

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