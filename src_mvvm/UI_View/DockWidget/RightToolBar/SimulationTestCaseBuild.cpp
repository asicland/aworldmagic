
#include <UI_View/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include "SimulationTestCaseBuild.h"

#define QMLPropName_currentTcName "currentTcName"

namespace UI_View
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			SimulationTestCaseBuild::SimulationTestCaseBuild(QWidget* parent)
				: Base(QUrl("qrc:/UI_View/DockWidget/RightToolBar/SimulationTestCaseBuild.qml"), parent)
			{
				// Expose this object to QML as a log provider.
				this->rootContext()->setContextProperty("compileLogProvider", this);

				connect(AwmSignal::GetInst(), &AwmSignal::signalSimulationTestCaseBuildDone,
					this, &SimulationTestCaseBuild::slotSimulationTestCaseBuildDone, Qt::QueuedConnection);

				connect(AwmSignal::GetInst(), &AwmSignal::signalSimulationTestCaseBuildSelectTc,
					this, &SimulationTestCaseBuild::slotSimulationTestCaseBuildSelectTc, Qt::QueuedConnection);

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

			void SimulationTestCaseBuild::SetQmlCurrentTcName(const QString& tcName)
			{
				QQuickItem* root = this->rootObject();
				if (!root) {
					return;
				}

				// Force onCurrentTcNameChanged even when tcName is unchanged.
				root->setProperty(QMLPropName_currentTcName,
					QDateTime::currentDateTime().toString(QStringLiteral("yyyy/MM/dd HH:mm:ss.zzz")));
				root->setProperty(QMLPropName_currentTcName, tcName);
			}

			void SimulationTestCaseBuild::slotSimulationTestCaseBuildSelectTc(QString tcName)
			{
				SetQmlCurrentTcName(tcName);
			}

			void SimulationTestCaseBuild::slotSimulationTestCaseBuildDone(QString tcName, QString buildLogPathFileName)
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

				// Cache per test case.
				const bool isNewKey = !_logLinesByTc.contains(tcName);
				_logLinesByTc.insert(tcName, lines);

				if (isNewKey)
				{
					emit knownTestCasesChanged();
				}

				SetQmlCurrentTcName(tcName);
			}

			QVariantList SimulationTestCaseBuild::getLogLines(const QString& tcName) const
			{
				QVariantList result;
				auto it = _logLinesByTc.constFind(tcName);
				if (it == _logLinesByTc.constEnd())
				{
					return result;
				}

				for (const QString& line : it.value())
				{
					result.append(line);
				}

				return result;
			}

			QStringList SimulationTestCaseBuild::getKnownTestCases() const
			{
				return _logLinesByTc.keys();
			}
						
			void SimulationTestCaseBuild::slotLineActivated(QString lineText)
			{
				// TODO: handle line activation (e.g. open file, navigate)
				
				QQuickItem* root = this->rootObject();
				Q_ASSERT(root != nullptr);
				if (root)
				{
					QString curTcName = root->property(QMLPropName_currentTcName).toString();

					//ALOGD("TC=["<<curTcName<<"]  line=["<<lineText<<"]");

					QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog> parser = AL_Behavior::TextParser::Factory::SimulationTestCaseBuildLog();
					QString fileName;
					int lineNo = -1;
					int columnNo = -1;
					const bool parsed = parser->Run_ErrorLine(lineText, fileName, lineNo, columnNo);
					//ALOGD("parsed=" << parsed << " fileName=" << fileName << " lineNo=" << lineNo << " columnNo=" << columnNo);
					if (parsed) {
						AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseBuildUserEditThisFile(curTcName, fileName, lineNo, columnNo);
					}
				}
			}

		} // end of 'namespace RightToolBar'
	} // end of 'namespace DockWidget'
} // end of 'namespace UI_View'



