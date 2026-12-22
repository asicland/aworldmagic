#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>


#include <AL_MainWindow/DockWidget/RightToolBar/ContextHelp.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ComponentInstanceDetail.h>
#include <AL_MainWindow/DockWidget/RightToolBar/AdhocPortEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ConfigurationDetail.h>
#include <AL_MainWindow/DockWidget/RightToolBar/InterfaceEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ConnectionEditor.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationTestCaseBuild.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationMakeTestBench.h>
#include <AL_MainWindow/DockWidget/RightToolBar/SimulationTestCaseRegression.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			// Changed: 15.09.2026 — Track instances so selection can skip auto-show when all docks hidden.
			QList<Base*> Base::_Instances;

			QSharedPointer<Base> Base::CreateObject(EMainMenu menuId, 
				QSharedPointer<AL_Interface::ModelMain> modelMain, 
				QMainWindow* mainWnd,
				AL_UI::DrawingBoard* designTab,
				QSharedPointer<AL_KactusAPI::ListParameterFinder> designParameterFinder
			)
			{

				QSharedPointer<Base> obj;

				switch (menuId)
				{
					case EMainMenu::Design_Context_Help:
						obj = QSharedPointer<Base>(new ContextHelp(menuId, modelMain, mainWnd, designTab));
						break;
					case EMainMenu::Design_Component_Instance_Detail:
						obj = QSharedPointer<Base>(new ComponentInstanceDetail(menuId, modelMain, mainWnd, designTab));
						break;
					case EMainMenu::Design_Adhoc_Port_Editor:
						obj = QSharedPointer<Base>(new AdhocPortEditor(menuId, modelMain, mainWnd, designTab, designParameterFinder));
						break;
					case EMainMenu::Design_Configuration_Detail:
						obj = QSharedPointer<Base>(new ConfigurationDetail(menuId, modelMain, mainWnd, designTab));
						break;
					case EMainMenu::Design_Interface_Editor:
						obj = QSharedPointer<Base>(new InterfaceEditor(menuId, modelMain, mainWnd, designTab));
						break;
					case EMainMenu::Design_Connection_Editor:
						obj = QSharedPointer<Base>(new ConnectionEditor(menuId, modelMain, mainWnd, designTab));
						break;

					case EMainMenu::Simulation_Select_Build_TestCase:
						obj = QSharedPointer<Base>(new SimulationTestCaseBuild(menuId, modelMain, mainWnd, designTab));
						break;

					case EMainMenu::Simulation_Make_TestBench:
						obj = QSharedPointer<Base>(new SimulationMakeTestBench(menuId, modelMain, mainWnd, designTab));
						break;

					case EMainMenu::Simulation_Regression_Select_TestCase:
						obj = QSharedPointer<Base>(new SimulationTestCaseRegression(menuId, modelMain, mainWnd, designTab));
						break;


					default:
						obj = nullptr;
				}

				if (obj != nullptr) {
					bool bret = obj->Init();
					Q_ASSERT(bret);
				}

				return obj;
			}

			Base::Base(EMainMenu menuId, const QString& title, 
				QSharedPointer<AL_Interface::ModelMain> modelMain, 
				QMainWindow* mainWnd,
				AL_UI::DrawingBoard* designTab
			)
				: _MenuId(menuId)
				, _MainWnd(mainWnd)
				, _DesignTab(designTab)
				, _ModelMain(modelMain)
				, _Dock(new QDockWidget(title, mainWnd))
			{
				_Instances.append(this);

				connect(AwmSignal::GetInst(), &AwmSignal::signalMenuActionChecked, this, &Base::slotMenuActionChecked);
				connect(AwmSignal::GetInst(), &AwmSignal::signalMenuActionUnChecked, this, &Base::slotMenuActionUnChecked);
			}

			//-----
			// Function: Base::~Base()
			// Date: 15.09.2026
			// Remove this panel from the IsAnyDockVisible() instance list.
			//-----
			Base::~Base()
			{
				_Instances.removeAll(this);
			}

			//-----
			// Function: Base::IsAnyDockVisible()
			// Date: 15.09.2026
			// True when at least one Right ToolBar dock is visible (Show state).
			//-----
			bool Base::IsAnyDockVisible()
			{
				for (Base* instance : _Instances)
				{
					if (instance != nullptr && instance->_Dock && instance->_Dock->isVisible())
					{
						return true;
					}
				}
				return false;
			}

			//-----
			// Function: Base::UncheckOtherIcons()
			// Date: 15.09.2026
			// Clear sibling icon checked state without changing dock visibility.
			//-----
			void Base::UncheckOtherIcons(EMainMenu keepMenuId)
			{
				for (Base* instance : _Instances)
				{
					if (instance == nullptr || instance->_MenuId == keepMenuId)
					{
						continue;
					}
					emit AwmSignal::GetInst()->signalMenuRequestChecked(instance->_MenuId, false, 0);
				}
			}

			QMainWindow* Base::GetMainWnd()
			{
				return _MainWnd;
			}

			EMainMenu Base::GetMenuId()
			{
				return _MenuId;
			}

			QSharedPointer<AL_Interface::ModelMain> Base::GetModelMain()
			{
				return _ModelMain;
			}

			AL_UI::DrawingBoard* Base::GetDesignTab()
			{
				return _DesignTab;
			}

			//-----
			// Function: Base::FlushVisiblePanel()
			// Date: 15.10.2026
			// Flush a visible right-dock panel without waiting for the inactive main window.
			//-----
			void Base::FlushVisiblePanel()
			{
				if (_Dock.isNull() || !_Dock->isVisible() || _Widget.isNull())
				{
					return;
				}

				_Widget->repaint();
			}

			//-----
			// Function: Base::FlushShownDock()
			// Date: 18.12.2026
			// Repaint a just-shown right dock and its panel on an inactive main window.
			//-----
			void Base::FlushShownDock()
			{
				if (_Dock.isNull() || !_Dock->isVisible())
				{
					return;
				}

				_Dock->repaint();
				if (!_Widget.isNull())
				{
					_Widget->repaint();
				}
			}

			// Changed: 05.09.2026 — Tag Qt-widget Right docks for scoped Metro QSS.
			// Skip QML simulation docks so their chrome is unchanged.
			bool Base::Init()
			{
				_Dock->setVisible(false);
				_Dock->setMinimumWidth(500);
				_Dock->setAllowedAreas(Qt::RightDockWidgetArea);
				_Dock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

				_Widget = this->CreateWidget(_Dock.get());
				_Dock->setWidget(_Widget.get());
				_MainWnd->addDockWidget(Qt::RightDockWidgetArea, _Dock.get());

				// Scope awm-metro-base.qss to Widget editors only. Added: 05.09.2026
				const bool applyMetroQss =
					_MenuId != EMainMenu::Simulation_Select_Build_TestCase &&
					_MenuId != EMainMenu::Simulation_Make_TestBench &&
					_MenuId != EMainMenu::Simulation_Regression_Select_TestCase;
				if (applyMetroQss && _Widget) {
					_Dock->setObjectName(QStringLiteral("AwmRightToolBarDock"));
					_Widget->setObjectName(QStringLiteral("AwmRightToolBarPanel"));
				}

				return true;
			}

			void Base::slotMenuActionChecked(EMainMenu menuId)
			{
				if (menuId == _MenuId)
				{
					_Dock->setVisible(true);
				}
				else 
				{
					_Dock->setVisible(false);
					emit AwmSignal::GetInst()->signalMenuRequestChecked(_MenuId, false, 0);
				}
				
			}

			//-----
			// Function: Base::slotMenuActionUnChecked()
			// Changed: 15.09.2026 — While dock is already hidden, treat active-icon click as Show
			// (QML toggles checked→false; user intent is open, not stay hidden).
			//-----
			void Base::slotMenuActionUnChecked(EMainMenu menuId)
			{
				if (menuId != _MenuId)
				{
					return;
				}

				if (!_Dock->isVisible())
				{
					emit AwmSignal::GetInst()->signalMenuRequestChecked(_MenuId, true, 0);
					emit AwmSignal::GetInst()->signalMenuActionChecked(_MenuId);
					return;
				}

				_Dock->setVisible(false);
			}
			
			
		} // end of 'namespace RightToolBar'

	} // end of 'namespace DockWidget'

} // end of 'namespace AL_MainWindow'
