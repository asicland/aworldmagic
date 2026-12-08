
#include <UI_View/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include "SimulationMakeTestBench.h"

namespace UI_View
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			SimulationMakeTestBench::SimulationMakeTestBench(QWidget* parent)
				: Base(QUrl("qrc:/UI_View/DockWidget/RightToolBar/SimulationMakeTestBench.qml"), parent)
			{
				// Expose this object to QML as a log provider.
				this->rootContext()->setContextProperty("compileLogProvider", this);

				connect(AwmSignal::GetInst(), &AwmSignal::signalSimulationMakeTestBenchDone,
					this, &SimulationMakeTestBench::slotSimulationMakeTestBenchDone, Qt::QueuedConnection);

				QQuickItem* root = this->rootObject();
				if (root)
				{
					connect(root, SIGNAL(signalLineActivated(QString)), this, SLOT(slotLineActivated(QString)));
				}
				else
				{
					connect(this, &QQuickWidget::statusChanged, this, [this](QQuickWidget::Status status) {
						if (status == QQuickWidget::Ready)
						{
							QQuickItem* r = this->rootObject();
							if (r)
								connect(r, SIGNAL(signalLineActivated(QString)), this, SLOT(slotLineActivated(QString)));
						}
					});
				}
			}

			void SimulationMakeTestBench::slotSimulationMakeTestBenchDone(QString buildLogPathFileName)
			{
				QStringList lines;
				QFile file(buildLogPathFileName);
				if (file.open(QIODevice::ReadOnly | QIODevice::Text))
				{
					QTextStream in(&file);
					QString content = in.readAll();
					file.close();
					lines = content.split('\n');
				}

				_logLines = lines;

				QQuickItem* root = this->rootObject();
				if (root)
				{
					QVariantList list;
					for (const QString& line : _logLines)
						list.append(line);
					root->setProperty("contentLines", list);
					QMetaObject::invokeMethod(root, "scrollListViewToEnd", Qt::QueuedConnection);
				}
			}
						
			void SimulationMakeTestBench::slotLineActivated(QString lineText)
			{
				ALOGD(lineText);
				QQuickItem* root = this->rootObject();
				if (!root)
					return;

				QSharedPointer<AL_Interface::BehaviorTextParser_SimulationMakeTestBenchLog> parser = AL_Behavior::TextParser::Factory::SimulationMakeTestBenchLog();
				QString locaPathFileName;
				int lineNo = -1;
				int columnNo = -1;
				const bool parsed = parser->Run_ErrorLine(lineText, locaPathFileName, lineNo, columnNo);
				if (parsed)
					AwmSignal2::GetInst()->signalProjectDesignSimulationMakeTestBenchUserEditThisFile(locaPathFileName, lineNo, columnNo);
			}

		} // end of 'namespace RightToolBar'
	} // end of 'namespace DockWidget'
} // end of 'namespace UI_View'



