#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/InterfaceEditor.h>

#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/HWDesign/HWDesignDiagram.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			InterfaceEditor::InterfaceEditor(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Interface Editor", modelMain, mainWnd, designTab)
			{

				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &InterfaceEditor::slotDesignDiagramNotifyUserComponentSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserInterfaceSelected, this, &InterfaceEditor::slotDesignDiagramNotifyUserInterfaceSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserConnectionSelected, this, &InterfaceEditor::slotDesignDiagramNotifyUserConnectionSelected);

				// Changed: 15.10.2026 — Main and tear-off tab switches both emit this signal
				// with the current document. Do not listen to the main DrawingBoard index.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged,
					this, &InterfaceEditor::slotWindowsDesignTabDocumentChanged, Qt::UniqueConnection);
			}

			//-----
			// Function: InterfaceEditor::CreateWidget()
			// Changed: 22.12.2026 — Pass ProjectLibraryHandler. Design absDefs such as
			// asicland:if_ahb:ahb3lite:a0 live in the project library, which is the same
			// library the HW design widget uses. Global Library does not contain those VLNVs.
			//-----
			QSharedPointer<QWidget> InterfaceEditor::CreateWidget(QWidget *parent)
			{
				// Changed: 22.12.2026 — Read absDef and port-map documents from the project library.
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
					this->GetModelMain()->ModelProject()->GetProjectLibraryHandler();
				AL_UI::InterfaceEditor* interfaceEditor = new AL_UI::InterfaceEditor(parent, projectLibraryHandler.get());
				
				_Widget.reset(interfaceEditor);
				return _Widget;
			}

			//-----
			// Function: InterfaceEditor::slotWindowsDesignTabDocumentChanged()
			// Changed: 15.10.2026 — Clear when the current tab from signalWindowsDesignTabDocumentChanged
			// is not a design. A design tab still waits for an interface selection.
			//-----
			// Changed: 15.10.2026 — isSenderMainWindow selects the repaint path. This slot does not return early.
			void InterfaceEditor::slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow)
			{
				// Changed: 15.10.2026 — The document is the current tab, including a tear-off board.
				if (dynamic_cast<AL_UI::DesignWidget*>(document) == nullptr)
				{
					_Widget->clear();
				}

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

			void InterfaceEditor::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
			{
				_Widget->clear();
			}

			//-----
			// Function: InterfaceEditor::slotDesignDiagramNotifyUserInterfaceSelected()
			// Changed: 29.10.2026 — Use the diagram from the selection signal. After tear-off the
			// main DrawingBoard current tab is a different document, so GetDesignTab() is not the
			// design that owns the selected interface.
			//-----
			void InterfaceEditor::slotDesignDiagramNotifyUserInterfaceSelected(QObject* diagram, QObject* inf)
			{
				// Changed: 29.10.2026 — Drop the event when the sender or endpoint was destroyed.
				QPointer<QObject> diagramGuard(diagram);
				QPointer<QObject> interfaceGuard(inf);
				if (diagramGuard.isNull() || interfaceGuard.isNull())
				{
					return;
				}

				AL_UI::DesignDiagram* designDiagram = dynamic_cast<AL_UI::DesignDiagram*>(diagramGuard.data());
				AL_UI::ConnectionEndpoint* interface = dynamic_cast<AL_UI::ConnectionEndpoint*>(interfaceGuard.data());
				if (designDiagram == nullptr || interface == nullptr)
				{
					return;
				}

				if (interface->isAdHoc())
				{
					_Widget->clear();
				}
				else
				{
					// Changed: 29.10.2026 — The signal diagram's parent is the design widget,
					// including a tear-off board. Do not read GetDesignTab()->currentWidget().
					AL_UI::DesignWidget* designWidget = designDiagram->getParent();
					if (designWidget == nullptr)
					{
						return;
					}

					_Widget->setInterface(interface,
						designDiagram->getDesign(),
						designDiagram->getDesignConfiguration(),
						designWidget->getOpenViewName(),
						designWidget->getEditProvider(),
						designWidget->isProtected());
				}

				// Changed: 15.09.2026 — RequestChecked alone no longer shows docks (QML does not
				// re-emit DesignButtonChecked); ActionChecked drives Base mutual-exclusive dock visibility.
				// Changed: 15.09.2026 — Auto-show only when a Right dock is already visible;
				// otherwise update exclusive icons only.
				emit AwmSignal::GetInst()->signalMenuRequestChecked(this->GetMenuId(), true, 0);
				if (Base::IsAnyDockVisible())
				{
					emit AwmSignal::GetInst()->signalMenuActionChecked(this->GetMenuId());
				}
				else
				{
					Base::UncheckOtherIcons(this->GetMenuId());
				}

				// Changed: 29.10.2026 — Tear-off leaves the main window inactive, so repaint the dock now.
				FlushVisiblePanel();
			}

			void InterfaceEditor::slotDesignDiagramNotifyUserConnectionSelected(QObject* diagram, QObject* in_connection)
			{
				_Widget->clear();
			}

		}
	}
}