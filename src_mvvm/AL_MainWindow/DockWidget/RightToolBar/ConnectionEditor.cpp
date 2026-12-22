#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ConnectionEditor.h>

#include <UI/HWDesign/HWDesignDiagram.h>
#include <UI/Common/DesignWidget.h>
#include <UI/Common/graphicsItems/GraphicsConnection.h>
#include <UI/Common/graphicsItems/ComponentItem.h>




namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			ConnectionEditor::ConnectionEditor(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Connection Editor", modelMain, mainWnd, designTab)
			{

				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserComponentSelected, this, &ConnectionEditor::slotDesignDiagramNotifyUserComponentSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserInterfaceSelected, this, &ConnectionEditor::slotDesignDiagramNotifyUserInterfaceSelected);
				connect(AwmSignal::GetInst(), &AwmSignal::signalDesignDiagramNotifyUserConnectionSelected, this, &ConnectionEditor::slotDesignDiagramNotifyUserConnectionSelected);
				// Changed: 15.10.2026 — Main and tear-off tab switches both emit this signal
				// with the current document. Do not listen to the main DrawingBoard index.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged,
					this, &ConnectionEditor::slotWindowsDesignTabDocumentChanged, Qt::UniqueConnection);
			}

			//-----
			// Function: ConnectionEditor::CreateWidget()
			// Changed: 22.12.2026 — Pass ProjectLibraryHandler. Mapped-bound evaluation
			// loads the abstraction definition from the same project library as the design.
			//-----
			QSharedPointer<QWidget> ConnectionEditor::CreateWidget(QWidget *parent)
			{
				// Changed: 22.12.2026 — Read absDef documents from the project library.
				QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibraryHandler =
					this->GetModelMain()->ModelProject()->GetProjectLibraryHandler();
				AL_UI::ConnectionEditor* connectionEditor = new AL_UI::ConnectionEditor(projectLibraryHandler.get(), parent);

				_Widget.reset(connectionEditor);
				return _Widget;
			}

			//-----
			// Function: ConnectionEditor::slotWindowsDesignTabDocumentChanged()
			// Changed: 15.10.2026 — Clear when the current tab from signalWindowsDesignTabDocumentChanged
			// is not a design. A design tab still waits for a connection selection.
			//-----
			// Changed: 15.10.2026 — isSenderMainWindow selects the repaint path. This slot does not return early.
			void ConnectionEditor::slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow)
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

			void ConnectionEditor::slotDesignDiagramNotifyUserComponentSelected(QObject* diagram, QObject* componentItem)
			{
				_Widget->clear();
			}

			void ConnectionEditor::slotDesignDiagramNotifyUserInterfaceSelected(QObject* diagram, QObject* inf)
			{
				_Widget->clear();
			}

			//-----
			// Function: ConnectionEditor::slotDesignDiagramNotifyUserConnectionSelected()
			// Changed: 16.10.2026 — Use the diagram from the selection signal. After tear-off
			// the main DrawingBoard current tab is a different document, and a C-cast of that
			// widget made getDiagram() return an invalid pointer.
			//-----
			void ConnectionEditor::slotDesignDiagramNotifyUserConnectionSelected(QObject* diagramObj, QObject* in_connection)
			{
				// Changed: 16.10.2026 — Drop the event when the sender or connection was destroyed.
				QPointer<QObject> diagramGuard(diagramObj);
				QPointer<QObject> connectionGuard(in_connection);
				if (diagramGuard.isNull() || connectionGuard.isNull())
				{
					return;
				}

				// Changed: 16.10.2026 — The signal carries the diagram that owns the selection.
				// Do not read GetDesignTab()->currentWidget().
				AL_UI::DesignDiagram* diagram = dynamic_cast<AL_UI::DesignDiagram*>(diagramGuard.data());
				AL_UI::GraphicsConnection* connection = dynamic_cast<AL_UI::GraphicsConnection*>(connectionGuard.data());
				if (diagram == nullptr || connection == nullptr)
				{
					return;
				}

				_Widget->setConnection(connection, diagram);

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

				/* Sample Code to print WireAbstraction Properties */
#if 0 //def _DEBUG
				AL_UI::DesignDiagram* diagram = (AL_UI::DesignDiagram*)diagramObj;

				const AL_UI::ConnectionEndpoint* endpoint1 = connection->endpoint1();
				const AL_UI::ConnectionEndpoint* endpoint2 = connection->endpoint2();

				ALOGD(QString("endpoint1=%1").arg(endpoint1->name()));
				ALOGD(QString("endpoint2=%1").arg(endpoint2->name()));

				QSharedPointer<AL_IPXACTModels::BusInterface> bus1 = endpoint1->getBusInterface();
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> absTypeList1 = bus1->getAbstractionTypes();
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMap1 = bus1->getAllPortMaps();

				for (auto absType : *absTypeList1) {

					QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> absVlnvRef1 = absType->getAbstractionRef();
					VLNV absVlnv = *(absVlnvRef1.data());
					QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = this->GetModelMain()->GetModelProject()->GetProjectLibraryHandler()->getModel(absVlnv).staticCast<AL_IPXACTModels::AbstractionDefinition>();

					for (auto p : *portMap1) {

						QString logicalPortName = p->getLogicalPort()->name_;
						ALOGD("p->getLogicalPort()->name_=" << logicalPortName);

						QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbs = absDef->getPort(logicalPortName);
						if (portAbs != nullptr) {
							QSharedPointer<AL_IPXACTModels::WireAbstraction> portWireAbs = portAbs->getWire();
							ALOGD(" portWireAbs->getDefaultValue()=" << portWireAbs->getDefaultValue());
							ALOGD(" portWireAbs->hasMasterPort()=" << portWireAbs->hasMasterPort());
							ALOGD(" portWireAbs->hasMasterPort()=" << portWireAbs->hasSlavePort());
						}
						//AL_IPXACTModels::Qualifier qualifier1 = portAbs1->getQualifier();
						//ALOGD(QString("IsAddress=%1").arg(qualifier1.isAddress()));
						//ALOGD(QString("isClock=%1").arg(qualifier1.isClock()));
						//ALOGD(QString("isReset=%1").arg(qualifier1.isReset()));
					}
					break;
				}
#endif
			}

#if 0
			bool IsResetWire(const AL_UI::ConnectionEndpoint* endpoint1, const AL_UI::ConnectionEndpoint* endpoint2, QSharedPointer<AL_AwmApi::ProjectLibraryHandler> projectLibrary) {
			  
				ALOGD(QString("endpoint1=%1").arg(endpoint1->name()));
				ALOGD(QString("endpoint2=%1").arg(endpoint2->name()));

				QSharedPointer<AL_IPXACTModels::BusInterface> bus1 = endpoint1->getBusInterface();
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::AbstractionType>>> absTypeList1 = bus1->getAbstractionTypes();
				QSharedPointer<QList<QSharedPointer<AL_IPXACTModels::PortMap>>> portMap1 = bus1->getAllPortMaps();

				for (auto absType : *absTypeList1) {

					QSharedPointer<AL_IPXACTModels::ConfigurableVLNVReference> absVlnvRef1 = absType->getAbstractionRef();
					VLNV absVlnv = *(absVlnvRef1.data());
					QSharedPointer<AL_IPXACTModels::AbstractionDefinition> absDef = projectLibrary->getModel(absVlnv).staticCast<AL_IPXACTModels::AbstractionDefinition>();

					for (auto p : *portMap1) {

						QString logicalPortName = p->getLogicalPort()->name_;
						ALOGD("p->getLogicalPort()->name_=" << logicalPortName);

						QSharedPointer<AL_IPXACTModels::PortAbstraction> portAbs = absDef->getPort(logicalPortName);
						if (portAbs != nullptr) {
							QSharedPointer<AL_IPXACTModels::WireAbstraction> portWireAbs = portAbs->getWire();
							ALOGD(" portWireAbs->getDefaultValue()=" << portWireAbs->getDefaultValue());
							ALOGD(" portWireAbs->hasMasterPort()=" << portWireAbs->hasMasterPort());
							ALOGD(" portWireAbs->hasMasterPort()=" << portWireAbs->hasSlavePort());
						}
						//AL_IPXACTModels::Qualifier qualifier1 = portAbs1->getQualifier();
						//ALOGD(QString("IsAddress=%1").arg(qualifier1.isAddress()));
						//ALOGD(QString("isClock=%1").arg(qualifier1.isClock()));
						//ALOGD(QString("isReset=%1").arg(qualifier1.isReset()));
					}
					break;
				}

			}
#endif

		}
	}
}