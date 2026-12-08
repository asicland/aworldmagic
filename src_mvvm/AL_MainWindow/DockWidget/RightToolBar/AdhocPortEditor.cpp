#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_MainWindow/DockWidget/RightToolBar/AdhocPortEditor.h>

#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/HWDesign/HWDesignDiagram.h>
#include <UI/HWDesign/HWComponentItem.h>
#include <UI/Common/graphicsItems/ConnectionEndpoint.h>
#include <UI/HWDesign/AdHocItem.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			AdhocPortEditor::AdhocPortEditor(EMainMenu menuId, 
				QSharedPointer<AL_Interface::ModelMain> modelMain,
				QMainWindow* mainWnd,
				AL_UI::DrawingBoard* designTab,
				QSharedPointer<AL_KactusAPI::ParameterFinder> designParameterFinder
			)
				: Base(menuId, "Ad-Hoc Port Editor", modelMain, mainWnd, designTab)
				, _DesignParameterFinder(designParameterFinder)
			{

				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &AdhocPortEditor::slotDesignDiagramNotifyUserComponentSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserInterfaceSelected, this, &AdhocPortEditor::slotDesignDiagramNotifyUserInterfaceSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserConnectionSelected, this, &AdhocPortEditor::slotDesignDiagramNotifyUserConnectionSelected);

				// Changed: 15.10.2026 — Main and tear-off tab switches both emit this signal
				// with the current document. Do not listen to the main DrawingBoard index.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged,
					this, &AdhocPortEditor::slotWindowsDesignTabDocumentChanged, Qt::UniqueConnection);
				connect(designTab, &AL_UI::DrawingBoard::lastDocumentClosed, this, [this]() {
					_Widget->clearVisibilityData();
					_Widget->clearPortData();
				});
			}

			QSharedPointer<QWidget> AdhocPortEditor::CreateWidget(QWidget *parent)
			{
				QSharedPointer<AL_KactusAPI::LibraryInterface> globalLibraryHandler = this->GetModelMain()->ModelGlobalLibrary()->GetGlobalLibraryHandler();
				AL_UI::AdhocEditor* adhocEditor = new AL_UI::AdhocEditor(_DesignParameterFinder, parent);

				_Widget.reset(adhocEditor);
				return _Widget;
			}

			//-----
			// Function: AdhocPortEditor::slotWindowsDesignTabDocumentChanged()
			// Changed: 15.10.2026 — Repaint when isSenderMainWindow is false. The sender check is if/else.
			// Changed: 15.10.2026 — Take the current tab from signalWindowsDesignTabDocumentChanged.
			// A missing or non-design document clears visibility and port data.
			//-----
			void AdhocPortEditor::slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow)
			{
				if (!_Widget.isNull())
				{
					if (AwmSignal::IsApplicationShuttingDown())
					{
						_Widget->clearVisibilityData();
						_Widget->clearPortData();
					}
					// Changed: 15.10.2026 — The document is the current tab, including a tear-off board.
					else if (document == nullptr || dynamic_cast<AL_UI::DesignWidget*>(document) == nullptr)
					{
						_Widget->clearVisibilityData();
						_Widget->clearPortData();
					}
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

			//-----
			// Function: AdhocPortEditor::slotDesignDiagramNotifyUserComponentSelected()
			// Changed: 29.10.2026 — Resolve the HW design from the selection signal. After tear-off
			// the main DrawingBoard current tab is a different document.
			//-----
			void AdhocPortEditor::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
			{
				// Changed: 29.10.2026 — Drop the event when the sender or component was destroyed.
				QPointer<QObject> diagramGuard(diagram);
				QPointer<QObject> componentGuard(componentItem);

				_Widget->clearPortData();

				if (diagramGuard.isNull() || componentGuard.isNull())
				{
					_Widget->clearVisibilityData();
					return;
				}

				AL_UI::DesignDiagram* designDiagram = dynamic_cast<AL_UI::DesignDiagram*>(diagramGuard.data());
				if (designDiagram == nullptr)
				{
					_Widget->clearVisibilityData();
					return;
				}

				// Changed: 29.10.2026 — The signal diagram's parent is the HW design widget,
				// including a tear-off board. Do not read GetDesignTab()->currentWidget().
				AL_UI::HWDesignWidget* hwDesignWidget = dynamic_cast<AL_UI::HWDesignWidget*>(designDiagram->getParent());
				if (hwDesignWidget == nullptr || designDiagram != hwDesignWidget->getDiagram())
				{
					_Widget->clearVisibilityData();
					return;
				}

				AL_UI::HWComponentItem* hwComponent = dynamic_cast<AL_UI::HWComponentItem*>(componentGuard.data());
				if (hwComponent == nullptr || hwComponent->scene() == nullptr)
				{
					_Widget->clearVisibilityData();
					return;
				}

				QSharedPointer<AL_IPXACTModels::Design> containingDesign = designDiagram->getDesign();
				if (containingDesign.isNull())
				{
					_Widget->clearVisibilityData();
					return;
				}

				_Widget->setVisibilityData(hwComponent, containingDesign, hwDesignWidget->getEditProvider(),
					hwDesignWidget->isProtected());

				// Changed: 29.10.2026 — Tear-off leaves the main window inactive, so repaint the dock now.
				FlushVisiblePanel();
			}

			//-----
			// Function: AdhocPortEditor::slotDesignDiagramNotifyUserInterfaceSelected()
			// Changed: 29.10.2026 — Resolve the HW design from the selection signal. After tear-off
			// the main DrawingBoard current tab is a different document.
			//-----
			void AdhocPortEditor::slotDesignDiagramNotifyUserInterfaceSelected(QObject* diagram, QObject* inf)
			{
				// Changed: 29.10.2026 — Drop the event when the sender or endpoint was destroyed.
				QPointer<QObject> diagramGuard(diagram);
				QPointer<QObject> interfaceGuard(inf);

				_Widget->clearVisibilityData();

				if (interfaceGuard.isNull() || diagramGuard.isNull())
				{
					_Widget->clearPortData();
					return;
				}

				AL_UI::ConnectionEndpoint* interface = dynamic_cast<AL_UI::ConnectionEndpoint*>(interfaceGuard.data());
				if (interface == nullptr)
				{
					_Widget->clearPortData();
					return;
				}

				QGraphicsItem* interfaceItem = dynamic_cast<QGraphicsItem*>(interface);
				if (interfaceItem != nullptr && interfaceItem->scene() == nullptr)
				{
					_Widget->clearPortData();
					return;
				}

				if (!interface->isAdHoc())
				{
					_Widget->clearPortData();
					return;
				}

				AL_UI::AdHocItem* adhocEndPoint = dynamic_cast<AL_UI::AdHocItem*>(interface);
				if (adhocEndPoint == nullptr)
				{
					_Widget->clearPortData();
					return;
				}

				// Changed: 29.10.2026 — The signal diagram's parent is the HW design widget,
				// including a tear-off board. Do not read GetDesignTab()->currentWidget().
				AL_UI::DesignDiagram* designDiagram = dynamic_cast<AL_UI::DesignDiagram*>(diagramGuard.data());
				if (designDiagram == nullptr)
				{
					_Widget->clearPortData();
					return;
				}

				AL_UI::HWDesignWidget* hwDesignWidget = dynamic_cast<AL_UI::HWDesignWidget*>(designDiagram->getParent());
				if (hwDesignWidget == nullptr)
				{
					_Widget->clearPortData();
					return;
				}

				AL_UI::HWDesignDiagram* hwDiagram = dynamic_cast<AL_UI::HWDesignDiagram*>(hwDesignWidget->getDiagram());
				if (hwDiagram == nullptr || hwDiagram != diagramGuard.data())
				{
					_Widget->clearPortData();
					return;
				}

				_Widget->setPortData(adhocEndPoint, hwDiagram, hwDesignWidget->getEditProvider());

				AL_UI::AdHocEnabled* dataSource = dynamic_cast<AL_UI::AdHocEnabled*>(adhocEndPoint->encompassingComp());
				if (dataSource == nullptr)
				{
					_Widget->clearVisibilityData();
					// Changed: 29.10.2026 — Port data was written while the main window may be inactive.
					FlushVisiblePanel();
					return;
				}

				QSharedPointer<AL_IPXACTModels::Design> containingDesign = hwDiagram->getDesign();
				if (containingDesign.isNull())
				{
					_Widget->clearVisibilityData();
					// Changed: 29.10.2026 — Port data was written while the main window may be inactive.
					FlushVisiblePanel();
					return;
				}

				_Widget->setVisibilityData(dataSource, containingDesign, hwDesignWidget->getEditProvider(),
					hwDesignWidget->isProtected());

				// Changed: 29.10.2026 — Tear-off leaves the main window inactive, so repaint the dock now.
				FlushVisiblePanel();
			}

			void AdhocPortEditor::slotDesignDiagramNotifyUserConnectionSelected(QObject* diagram, QObject* in_connection)
			{
				_Widget->clearVisibilityData();
				_Widget->clearPortData();
			}

		} // end of 'namespace  RightToolBar'
	}
}