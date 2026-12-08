#pragma once

#include <AL_Model/BuildOptionsH.h>
#include <AwmQT/BuildOptions_Enum.h>
#include <AL_Comm/AwmClass.h>

namespace AL_Model
{
	namespace TextArea
	{
		class LogData : public QAbstractItemModel
		{
			Q_OBJECT

		private:
			const int _ColumnCount = 4;
			class Row
			{
			private:
				EWorkType _WorkType;
				ELogType _LogType;
				QString _LogData;
				QDateTime _DateTime;

			public:
				Row(EWorkType workType, ELogType logType, QString msg);

				EWorkType WorkType();
				ELogType LogType();
				QString LogData();
				QDateTime DateTime();
			};

		private:
			//QStringList m_Data;
			QList<Row*> _Data;
			QQueue<Row*> _DataTemp;
			Row* _LastInputRow;

		public:
			LogData(QObject* parent = nullptr);
			~LogData();

			// QAbstractItemModel interface
			QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
			QModelIndex parent(const QModelIndex& child) const override;
			int rowCount(const QModelIndex& parent = QModelIndex()) const override;
			int columnCount(const QModelIndex& parent = QModelIndex()) const override;
			QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
			QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

			// Methods to manipulate data
			void AppMsg(const QString& message);
			void AppMsg(const QStringList& msgList);
			void Python(const QStringList& msgList);
			void Python(const QString& message);
			
			void Simulator(const QString& message);
			void SimulatorCompile(const QString& message);
			void SimulatorRun(const QString& message);
			void SimulatorMakeTestBench(const QString& message);
			void SimulatorSyncRemoteProject(const QString& message);
			void SimulatorBuildAndRunTestCase(const QString& message);

			void GlobalLibraryNewBus(const QString& message);

			void Notice(const QString& message);
			void Error(const QString& message);
			void Undefined(const QString& message);

			void LogWork(EWorkType workType, ELogType logType, const QString& message);
			void LogWork(const AwmLog& logMsg);
			void LogWork(const QList<AwmLog>& msgList);
			void LogWorkList(EWorkType workType, ELogType logType, const QStringList& msgs);

			Q_INVOKABLE void clear();

			//void insertLogData(int row, const QString& message);
			//void removeLogData(int row);
			//QString getLogData(int row) const;

		private:
			void Add(EWorkType workType, ELogType logType, const QString& message);
			void Add(EWorkType workType, ELogType logType, const QStringList& msgList);
			void ParsingTagFuncMsg(const QString& msg, QString* retTag, QString* retFunc, QString* retMsg);

		private slots:
			void slotSystemDispatchTimer();
		};

	}

}

