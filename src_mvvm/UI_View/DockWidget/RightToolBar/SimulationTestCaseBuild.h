#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			class UI_VIEW_EXPORT SimulationTestCaseBuild : public Base
			{
				Q_OBJECT

				Q_PROPERTY(QStringList knownTestCases READ getKnownTestCases NOTIFY knownTestCasesChanged)

			private:
				QMap<QString, QStringList> _logLinesByTc;

			public:
				explicit SimulationTestCaseBuild(QWidget* parent);

				Q_INVOKABLE QVariantList getLogLines(const QString& tcName) const;
				QStringList getKnownTestCases() const;

			signals:
				void knownTestCasesChanged();

			private:
				void SetQmlCurrentTcName(const QString& tcName);

			private slots:
				void slotSimulationTestCaseBuildDone(QString tcName, QString buildLogPathFileName);
				void slotSimulationTestCaseBuildSelectTc(QString tcName);
				void slotLineActivated(QString lineText);
			};
		
		} // end of 'namespace RightToolBar'
	} // end of 'namespace DockWidget'
} // end of 'namespace UI_View'

