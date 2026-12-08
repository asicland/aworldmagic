#include <AL_MainWindow/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ConfigurationDetail.h>

#include <UI/HWDesign/HWDesignWidget.h>
#include <UI/HWDesign/HWDesignDiagram.h>
#include <UI/HWDesign/HWComponentItem.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			ConfigurationDetail::ConfigurationDetail(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Design Configuration Details", modelMain, mainWnd, designTab)
			{

				// Changed: 15.10.2026 — Main and tear-off tab switches both emit this signal
				// with the current document. Do not listen to the main DrawingBoard index.
				connect(AwmSignal2::GetInst(), &AwmSignal2::signalWindowsDesignTabDocumentChanged,
					this, &ConfigurationDetail::slotWindowsDesignTabDocumentChanged, Qt::UniqueConnection);
			}

			QSharedPointer<QWidget> ConfigurationDetail::CreateWidget(QWidget *parent)
			{
				QSharedPointer<AL_KactusAPI::LibraryInterface> globalLibraryHandler = this->GetModelMain()->ModelGlobalLibrary()->GetGlobalLibraryHandler();
				AL_UI::ConfigurationEditor* configEditor = new AL_UI::ConfigurationEditor(globalLibraryHandler.get(), parent);

				_Widget.reset(configEditor);
				return _Widget;
			}

			//-----
			// Function: ConfigurationDetail::slotWindowsDesignTabDocumentChanged()
			// Changed: 15.10.2026 — Repaint only when isSenderMainWindow is false. Main and
			// tear-off are both normal paths, so this slot does not return early.
			// Changed: 15.10.2026 — Take the current tab from signalWindowsDesignTabDocumentChanged
			// instead of a main-board tab index. A null or non-design document still clears the editor.
			// Changed: 08.10.2026 — Reject an empty tab the same way Component Instance Detail does.
			// Changed: 08.10.2026 — Bind the open DesignWidget so the View Configuration
			// table can edit that design's designConfiguration viewConfiguration entries.
			//-----
			void ConfigurationDetail::slotWindowsDesignTabDocumentChanged(QWidget* document, bool isSenderMainWindow)
			{
				// Changed: 15.10.2026 — The signal carries the current tab for the main window and tear-off hosts.
				AL_UI::DesignWidget* designWidget = dynamic_cast<AL_UI::DesignWidget*>(document);
				if (designWidget == nullptr)
				{
					_Widget->clear();
				}
				else
				{
					// Changed: 08.10.2026 — Load instance active views and lock the editor when the design is protected.
					_Widget->setConfiguration(designWidget);
					_Widget->setLocked(designWidget->isProtected());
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

		}
	}
}