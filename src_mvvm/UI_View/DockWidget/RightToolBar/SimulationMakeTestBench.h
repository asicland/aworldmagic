#pragma once

#include <UI_View/BuildOptionsH.h>
#include <UI_View/Base.h>

namespace UI_View
{
	namespace DockWidget
	{
		namespace RightToolBar
		{
			class UI_VIEW_EXPORT SimulationMakeTestBench : public Base
			{
				Q_OBJECT

			private:
				QStringList _logLines;

			public:
				explicit SimulationMakeTestBench(QWidget* parent);

			private slots:
				void slotSimulationMakeTestBenchDone(QString buildLogPathFileName);
				void slotLineActivated(QString lineText);
			};
		
		} // end of 'namespace RightToolBar'
	} // end of 'namespace DockWidget'
} // end of 'namespace UI_View'

