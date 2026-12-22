#pragma once

#include <AL_Interface/Model.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			class Base : public QObject
			{
				Q_OBJECT 

			public:
				static QSharedPointer<Base> CreateObject(EMainMenu menuId,
					QSharedPointer<AL_Interface::ModelMain> modelMain,
					QMainWindow* mainWnd,
					AL_UI::DrawingBoard* designTab,
					QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder
					);

				/*!
				 * True when any Right ToolBar dock panel is currently visible.
				 * Added: 15.09.2026
				 *
				 * Used so diagram selection updates icons without auto-showing docks
				 * while all panels are hidden.
				 *
				 * @return True if at least one Right ToolBar QDockWidget is visible.
				 */
				static bool IsAnyDockVisible();

				/*!
				 * Uncheck all Right ToolBar icons except keepMenuId (docks unchanged).
				 * Added: 15.09.2026
				 *
				 * Used when selection updates the active icon while all docks are hidden.
				 *
				 * @param [in] keepMenuId Menu id that should remain checked.
				 */
				static void UncheckOtherIcons(EMainMenu keepMenuId);

			private:
				EMainMenu _MenuId;
				QMainWindow* _MainWnd;
				AL_UI::DrawingBoard* _DesignTab;
				QSharedPointer<AL_Interface::ModelMain> _ModelMain;
				QScopedPointer<QDockWidget> _Dock;
				QSharedPointer<QWidget> _Widget;

				//! Live Right ToolBar Base instances for IsAnyDockVisible(). Added: 15.09.2026
				static QList<Base*> _Instances;

			protected:
				Base(EMainMenu menuId, 
					const QString& title, 
					QSharedPointer<AL_Interface::ModelMain> modelMain, 
					QMainWindow* mainWnd,
					AL_UI::DrawingBoard* designTab
				);
				// Changed: 15.09.2026 — Unregister from _Instances.
				~Base() override;

				// Changed: 05.09.2026 — Sets AwmRightToolBarDock/Panel names for scoped Metro QSS; skips QML docks.
				bool Init();

			protected:
				EMainMenu GetMenuId();
				QMainWindow* GetMainWnd();
				QSharedPointer<AL_Interface::ModelMain> GetModelMain();
				AL_UI::DrawingBoard* GetDesignTab();

				/*!
				 * Paint the dock panel immediately when it is visible.
				 * Added: 15.10.2026
				 *
				 * Tear-off tab switches update this panel while the frameless main window is
				 * inactive. update() waits for WM_PAINT, which that window does not deliver
				 * until a minimize/restore. repaint() flushes the backing store now.
				 */
				void FlushVisiblePanel();

				/*!
				 * Paint the dock and its panel immediately when the dock is visible.
				 * Added: 18.12.2026
				 *
				 * The first tear-off component selection shows this dock while the frameless
				 * main window is inactive. repaint() on both the dock and the panel flushes
				 * that first show without waiting for WM_PAINT.
				 */
				void FlushShownDock();

				virtual QSharedPointer<QWidget> CreateWidget(QWidget* parent) = 0;

			private slots:
				void slotMenuActionChecked(EMainMenu menuId);
				// Changed: 15.09.2026 — If dock already hidden, treat UnChecked as Show request.
				void slotMenuActionUnChecked(EMainMenu menuId);
			};
		}
		
	}
}
