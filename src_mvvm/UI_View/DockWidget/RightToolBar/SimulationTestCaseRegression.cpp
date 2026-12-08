
#include <UI_View/BuildOptions.h>
#include <AL_Comm/AwmSignal.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Behavior/Factory.h>
#include "SimulationTestCaseRegression.h"

#define QMLPropName_currentTcName "currentTcName"

namespace UI_View
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			SimulationTestCaseRegression::SimulationTestCaseRegression(QWidget* parent)
				: Base(QUrl("qrc:/UI_View/DockWidget/RightToolBar/SimulationTestCaseRegression.qml"), parent)
			{
				// Expose this object to QML as a log provider.
				this->rootContext()->setContextProperty("compileLogProvider", this);

				connect(AwmSignal::GetInst(), &AwmSignal::signalSimulationTestCaseRegressionDone,
					this, &SimulationTestCaseRegression::slotSimulationTestCaseRegressionDone, Qt::QueuedConnection);

				connect(AwmSignal::GetInst(), &AwmSignal::signalSimulationTestCaseRegressionSelectTc,
					this, &SimulationTestCaseRegression::slotSimulationTestCaseRegressionSelectTc, Qt::QueuedConnection);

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

			void SimulationTestCaseRegression::SetQmlCurrentTcName(const QString& tcName)
			{
				QQuickItem* root = this->rootObject();
				if (!root) {
					return;
				}

				root->setProperty(QMLPropName_currentTcName,
					QDateTime::currentDateTime().toString(QStringLiteral("yyyy/MM/dd HH:mm:ss.zzz")));
				root->setProperty(QMLPropName_currentTcName, tcName);
			}

			void SimulationTestCaseRegression::slotSimulationTestCaseRegressionSelectTc(QString tcName)
			{
				SetQmlCurrentTcName(tcName);
			}

			void SimulationTestCaseRegression::slotSimulationTestCaseRegressionDone(QString tcName, QString buildLogPathFileName)
			{
				QStringList lines;
				QFile file(buildLogPathFileName);
				if (file.open(QIODevice::ReadOnly | QIODevice::Text))
				{
					const qint64 fileSize = file.size();
					const qint64 oneMega = 1024 * 1024;
					const qint64 halfMega = 512 * 1024;

					QString content;

					if (fileSize > oneMega) {
						// Read first 512KB
						QByteArray firstPart = file.read(halfMega);

						// Read last 512KB
						QByteArray lastPart;
						if (fileSize > halfMega) {
							const qint64 seekPos = qMax<qint64>(0, fileSize - halfMega);
							if (file.seek(seekPos)) {
								lastPart = file.read(halfMega);
							}
						}
						file.close();

						content = QString::fromUtf8(firstPart);
						content += QLatin1String("\n");
						content += QLatin1String("===== LOG TRUNCATED (middle part omitted, showing first 512KB and last 512KB) =====");
						content += QLatin1String("\n");
						content += QString::fromUtf8(lastPart);
					}
					else {
						QTextStream in(&file);
						QString contentAll = in.readAll();
						file.close();
						content = contentAll;
					}

					lines = content.split(QLatin1Char('\n'));
				}

				// Cache per test case.
				const bool isNewKey = !_logLinesByTc.contains(tcName);
				_logLinesByTc.insert(tcName, lines);

				if (isNewKey)
				{
					emit knownTestCasesChanged();
				}

				SetQmlCurrentTcName(tcName);

				QQuickItem* root = this->rootObject();
				if (root) {
					QMetaObject::invokeMethod(root, "scrollListViewToEnd", Qt::QueuedConnection);
				}
			}

			QVariantList SimulationTestCaseRegression::getLogLines(const QString& tcName) const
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

			QStringList SimulationTestCaseRegression::getKnownTestCases() const
			{
				return _logLinesByTc.keys();
			}
						
			void SimulationTestCaseRegression::slotLineActivated(QString lineText)
			{
				// TODO: handle line activation (e.g. open file, navigate)
				
				//QQuickItem* root = this->rootObject();
				//Q_ASSERT(root != nullptr);
				//if (root)
				//{
				//	QString curTcName = root->property(QMLPropName_currentTcName).toString();

				//	//ALOGD("TC=["<<curTcName<<"]  line=["<<lineText<<"]");

				//	QSharedPointer<AL_Interface::BehaviorTextParser_SimulationTextCaseBuildLog> parser = AL_Behavior::TextParser::Factory::SimulationTestCaseRegressionLog();
				//	QString fileName;
				//	int lineNo = -1;
				//	int columnNo = -1;
				//	const bool parsed = parser->Run_ErrorLine(lineText, fileName, lineNo, columnNo);
				//	//ALOGD("parsed=" << parsed << " fileName=" << fileName << " lineNo=" << lineNo << " columnNo=" << columnNo);
				//	if (parsed) {
				//		AwmSignal2::GetInst()->signalProjectDesignSimulationTestCaseRegressionUserEditThisFile(curTcName, fileName, lineNo, columnNo);
				//	}
				//}
			}

		} // end of 'namespace RightToolBar'
	} // end of 'namespace DockWidget'
} // end of 'namespace UI_View'



