#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AL_Interface/Model.h>
#include <AL_Model/TextArea/LogData.h>
#include <AL_Comm/AwmSignal.h>

namespace AL_Model
{
	namespace TextArea
	{
		class AL_MODEL_EXPORT Log : public AL_Interface::ModelTextAreaLog
		{
			Q_OBJECT

		private:
			QSharedPointer<AL_Model::TextArea::LogData> _LogData;

		public:
			Log();

		public:
			virtual QSharedPointer<QAbstractItemModel> GetData() override;

			//virtual void Input(QString const& message) override;
			//virtual void Notice(QString const& message) override;
			//virtual void Error(QString const& message) override;
			//virtual void Undefined(QString const& message) override;

		private slots:
			void slotApp(const QString& message);
			void slotAppStringList(const QStringList& strList);
			void slotPythonStringList(const QStringList& strList);
			void slotNotice(const QString& message);
			void slotError(const QString& message);
			void slotUndefined(const QString& message);
			void slotPython(const QString& message);
			
			void slotSimulator(const QString& message);
			void slotSimulatorCompile(const QString& message);
			void slotSimulatorRun(const QString& message);
			void slotSimulatorMakeTestBench(const QString& message);
			void slotSimulatorSyncRemoteProject(const QString& message);
			void slotLogSimulatorBuildAndRunTestCase(const QString& message);

			void slotLogGlobalLibraryNewBus(const QString& message);

			void slotLogWork(EWorkType workType, ELogType logType, const QString& msg);
			void slotLogWork(const QList<AwmLog>& logList);
			void slotLogWorkList(EWorkType workType, ELogType logType, const QStringList& msgs);
			
		};
	}
}