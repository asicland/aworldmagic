#include <AL_MainWindow/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Comm/Props/AwmProperties.h>

#include <AL_MainWindow/DockWidget/RightToolBar/Base_RightToolBar.h>
#include <AL_MainWindow/DockWidget/RightToolBar/ContextHelp.h>

namespace AL_MainWindow
{
	namespace DockWidget
	{
		namespace  RightToolBar
		{
			ContextHelp::ContextHelp(EMainMenu menuId, QSharedPointer<AL_Interface::ModelMain> modelMain, QMainWindow* mainWnd, AL_UI::DrawingBoard* designTab)
				: Base(menuId, "Context Help", modelMain, mainWnd, designTab)
			{

                
			}

			QSharedPointer<QWidget> ContextHelp::CreateWidget(QWidget *parent)
			{
                AL_UI::ContextHelpBrowser* pContextHelpBrowser;
                
                // ... inside a class or function
                QString collectionFile = AwmProperties::Inst()->getGuiHelpDataPathName_QtHelpCollection_QHC(); //"c:\\work\\Help1\\Kactus2Help.qhc"; // e.g., in user's AppData
                QHelpEngine* helpEngine = new QHelpEngine(collectionFile);

                ALOGD("collectionFile="<< collectionFile);

                if (!helpEngine->setupData()) {
                    qDebug() << "Failed to set up help data:" << helpEngine->error();
                }
                else {
                    // Register the QCH file if needed, ensure it points to the deployed QCH file
                    QString qchFile = AwmProperties::Inst()->getGuiHelpDataPathName_QtCompressHelp_QCH(); //"c:\\work\\Help1\\Kactus2Help.qch";

                    ALOGD("qchFile=" << qchFile);

                    if (!helpEngine->registerDocumentation(qchFile)) {
                        qDebug() << "Failed to register documentation:" << helpEngine->error();
                    }
                }

                // Create the help window.
                //helpWnd_ = new HelpWindow(helpEngine, mainWindow_);

                // Create the context help browser.
                // Use the namespace with underscores to match the .qhp file
                pContextHelpBrowser = new AL_UI::ContextHelpBrowser(helpEngine, "qthelp://com.aworldmagic.help.260102.1114/doc", parent);

                QColor bgColor = QApplication::palette().color(QPalette::Window);
                QString style = QString("QTextBrowser { border: 5px solid transparent; "
                    "background-color: #%1}").arg(bgColor.rgb() & 0x00FFFFFF, 0, 16);
                pContextHelpBrowser->setStyleSheet(style);

                //contextHelpDock_->setWidget(contextHelpBrowser_);
                //mainWindow_->addDockWidget(Qt::RightDockWidgetArea, contextHelpDock_);

                //connect(this, SIGNAL(helpUrlRequested(QString const&)), contextHelpBrowser_, SLOT(onHelpRequested(QString const&)), Qt::UniqueConnection);
                connect(AwmSignal::GetInst(), &AwmSignal::signalHelpUrlRequested, pContextHelpBrowser, &AL_UI::ContextHelpBrowser::onHelpRequested);
                pContextHelpBrowser->onHelpRequested("welcome.html");

                _Widget.reset(pContextHelpBrowser);

				return _Widget;
			}

        } // end of 'namespace  RightToolBar'

	} // end of 'namespace DockWidget'

} // end of 'namespace AL_MainWindow'

