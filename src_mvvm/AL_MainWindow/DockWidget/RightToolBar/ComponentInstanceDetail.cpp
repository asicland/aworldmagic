#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ComponentInstanceDetail.h>

#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/HWDesign/HWDesignDiagram.h>
#include <UI/HWDesign/HWComponentItem.h>

namespace
{
	namespace Local
	{
		//-----
		// Function: RepaintRightToolBar()
		// Date: 18.12.2026
		// Paint the main-window right toolbar after a tear-off selection checks its icon.
		//-----
		void RepaintRightToolBar(QWidget* mainWindow)
		{
			if (mainWindow == nullptr)
			{
				return;
			}

			QToolBar* rightToolBar = mainWindow->findChild<QToolBar*>(QStringLiteral("AwmRightToolBar"));
			if (rightToolBar == nullptr)
			{
				return;
			}

			rightToolBar->repaint();
			// QToolBar places the QML view under an internal layout widget. Added: 18.12.2026
			const QList<QWidget*> toolBarChildren = rightToolBar->findChildren<QWidget*>();
			for (QWidget* child : toolBarChildren)
			{
				if (child != nullptr && child->isVisible())
				{
					child->repaint();
				}
			}
		}
	}
}

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			ComponentInstanceDetail::ComponentInstanceDetail(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Component Instance Details", modelMain, mainWnd, designTab)
			{

				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &ComponentInstanceDetail::slotDesignDiagramNotifyUserComponentSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserInterfaceSelected, this, &ComponentInstanceDetail::slotDesignDiagramNotifyUserInterfaceSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserConnectionSelected, this, &ComponentInstanceDetail::slotDesignDiagramNotifyUserConnectionSelected);

				// Changed: 15.10.2026 — Main and tear-off tab switches both emit this signal
				// with the current document. Do not listen to the main DrawingBoard index.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged,
					this, &ComponentInstanceDetail::slotWindowsDesignTabDocumentChanged, Qt::UniqueConnection);
			}

			QSharedPointer<QWidget> ComponentInstanceDetail::CreateWidget(QWidget *parent)
			{
				AL_UI::ComponentInstanceEditor * instanceEditor = new AL_UI::ComponentInstanceEditor(parent);

				_Widget.reset(instanceEditor);
				return _Widget;
			}

			//-----
			// Function: ComponentInstanceDetail::slotWindowsDesignTabDocumentChanged()
			// Changed: 15.10.2026 — Repaint when isSenderMainWindow is false. The sender check is if/else.
			// Changed: 15.10.2026 — Take the current tab from signalWindowsDesignTabDocumentChanged
			// so a tear-off HW Design updates this dock without reading the main board index.
			//-----
			void ComponentInstanceDetail::slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow)
			{
				// Changed: 15.10.2026 — A missing or non-design document clears the editor.
				AL_UI::DesignWidget* designwidget = dynamic_cast<AL_UI::DesignWidget*>(document);
				if (designwidget == nullptr)
				{
					_Widget->clear();
					if (isSenderMainWindow)
					{
						// The active main window already paints this dock.
					}
					else
					{
						FlushVisiblePanel();
					}
					return;
				}

				QSharedPointer<AL_IPXACTModels::Document> topItem =
					this->GetModelMain()->ModelProject()->GetProjectDesignHandler()->getModel(designwidget->getDocumentVLNV());
				QSharedPointer<AL_IPXACTModels::Component> topComponent = topItem.dynamicCast<AL_IPXACTModels::Component>();
				if (topComponent.isNull())
				{
					_Widget->clear();
					if (isSenderMainWindow)
					{
						// The active main window already paints this dock.
					}
					else
					{
						FlushVisiblePanel();
					}
					return;
				}

				QSharedPointer<AL_IPXACTModels::Model> topModel = topComponent->getModel();
				if (topModel.isNull())
				{
					_Widget->clear();
					if (isSenderMainWindow)
					{
						// The active main window already paints this dock.
					}
					else
					{
						FlushVisiblePanel();
					}
					return;
				}

				AL_UI::DesignDiagram* diagram = designwidget->getDiagram();
				if (diagram == nullptr)
				{
					_Widget->clear();
					if (isSenderMainWindow)
					{
						// The active main window already paints this dock.
					}
					else
					{
						FlushVisiblePanel();
					}
					return;
				}

				QSharedPointer<AL_IPXACTModels::View> activeView =
					topModel->findView(designwidget->getOpenViewName());

				_Widget->setContext(topComponent, diagram->getEditProvider());
				_Widget->setTopComponentActiveView(activeView);
				_Widget->setProtection(designwidget->isProtected());

				// Changed: 15.10.2026 — Tear-off leaves the frameless main window inactive, so repaint now.
				if (isSenderMainWindow)
				{
					// The active main window already paints this dock.
				}
				else
				{
					FlushVisiblePanel();
				}
			}

			//-----
			// Function: ComponentInstanceDetail::slotDesignDiagramNotifyUserComponentSelected()
			// Changed: 29.10.2026 — Use the diagram from the selection signal. After tear-off the
			// main DrawingBoard current tab is a different document, so GetDesignTab() is not the
			// HW Design that owns the selected instance.
			//-----
			void ComponentInstanceDetail::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
			{
				// Changed: 29.10.2026 — Drop the event when the sender or component was destroyed.
				QPointer<QObject> diagramGuard(diagram);
				QPointer<QObject> componentGuard(componentItem);
				if (diagramGuard.isNull() || componentGuard.isNull())
				{
					return;
				}

				AL_UI::DesignDiagram* designDiagram = dynamic_cast<AL_UI::DesignDiagram*>(diagramGuard.data());
				AL_UI::ComponentItem* component = dynamic_cast<AL_UI::ComponentItem*>(componentGuard.data());
				if (designDiagram == nullptr || component == nullptr)
				{
					return;
				}

				// Changed: 29.10.2026 — The signal diagram's parent is the HW design widget,
				// including a tear-off board. Do not read GetDesignTab()->currentWidget().
				AL_UI::HWDesignWidget* hwDesignWidget = dynamic_cast<AL_UI::HWDesignWidget*>(designDiagram->getParent());
				if (hwDesignWidget == nullptr)
				{
					return;
				}

				QSharedPointer<AL_IPXACTModels::Design> containingDesign = designDiagram->getDesign();
				_Widget->setComponentInstance(component, hwDesignWidget->getEditProvider(), containingDesign, designDiagram->getDesignConfiguration(), hwDesignWidget->getOpenViewName());

				// Changed: 18.12.2026 — A tear-off click shows this dock even when every right
				// dock is still hidden, then repaints the dock and AwmRightToolBar. The
				// frameless main window is inactive, so update() is not painted.
				// Changed: 15.09.2026 — RequestChecked alone no longer shows docks (QML does not
				// re-emit DesignButtonChecked); ActionChecked drives Base mutual-exclusive dock visibility.
				// Changed: 15.09.2026 — Auto-show only when a Right dock is already visible;
				// otherwise update exclusive icons only.
				// True when the selected instance is on a tear-off HW Design. Added: 18.12.2026
				const bool selectionFromTearOff = hwDesignWidget->window() != GetMainWnd();
				emit AwmSignal::GetInst()->signalMenuRequestChecked(this->GetMenuId(), true, 0);
				if (selectionFromTearOff || Base::IsAnyDockVisible())
				{
					emit AwmSignal::GetInst()->signalMenuActionChecked(this->GetMenuId());
				}
				else
				{
					Base::UncheckOtherIcons(this->GetMenuId());
				}

				// Changed: 18.12.2026 — Tear-off repaints the dock that just became visible.
				// Changed: 29.10.2026 — Tear-off leaves the main window inactive, so repaint the dock now.
				if (selectionFromTearOff)
				{
					FlushShownDock();
					Local::RepaintRightToolBar(GetMainWnd());
				}
				else
				{
					FlushVisiblePanel();
				}
			}

			void ComponentInstanceDetail::slotDesignDiagramNotifyUserInterfaceSelected(QObject* diagram, QObject* inf)
			{
				_Widget->clear();
			}

			void ComponentInstanceDetail::slotDesignDiagramNotifyUserConnectionSelected(QObject* diagram, QObject* in_connection)
			{
				_Widget->clear();
			}

		} // end of 'namespace  RightToolBar'
	}
}