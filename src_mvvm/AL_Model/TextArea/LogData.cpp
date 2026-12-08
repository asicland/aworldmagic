#include <AL_Model/BuildOptions.h>
#include <AL_Signal2/AwmSignal2.h>
#include <AL_Model/TextArea/LogData.h>

#define LOG_TAG_INFO    "INFO"
#define LOG_TAG_SYSTEM  "SYSTEM"
#define LOG_TAG_ERROR   "ERROR"
#define LOG_TAG_WARNING "WARNING"
#define LOG_TAG_EXCEPTION "EXCEPTION"
#define LOG_TAG_PASS "PASS"
#define LOG_TAG_FAIL "FAIL"

namespace AL_Model
{
	namespace TextArea
	{
		/*************************************************************
		class LogData::Row
		**************************************************************/
		LogData::Row::Row(EWorkType workType, ELogType logType, QString msg) :
			_WorkType(workType)
			, _LogType(logType)
			, _LogData(msg)
			, _DateTime(QDateTime::currentDateTime())
		{
		}

		EWorkType LogData::Row::WorkType()
		{
			return _WorkType;
		}
		ELogType LogData::Row::LogType()
		{
			return _LogType;
		}
		QString LogData::Row::LogData()
		{
			return _LogData;
		}
		QDateTime LogData::Row::DateTime()
		{
			return _DateTime;
		}


		/*************************************************************
		class LogData
		**************************************************************/
		LogData::LogData(QObject* parent)
			: QAbstractItemModel(parent)
			, _LastInputRow(nullptr)
		{
			connect(AwmSignal::GetInst(), &AwmSignal::signalSystemDispatchTimer, this, &LogData::slotSystemDispatchTimer);
		}

		LogData::~LogData()
		{
			// Free rows without notifying (object is being destroyed)
			for (Row* p : _Data) delete p;
			_Data.clear();
			while (!_DataTemp.isEmpty()) delete _DataTemp.dequeue();
			_LastInputRow = nullptr;
		}

		QModelIndex LogData::index(int row, int column, const QModelIndex& parent) const
		{
			Q_UNUSED(parent)

				if (row < 0 || row >= _Data.size() || column < 0 || column >= _ColumnCount)
					return QModelIndex();

			return createIndex(row, column);
		}

		QModelIndex LogData::parent(const QModelIndex& child) const
		{
			Q_UNUSED(child)
				// This is a flat list, so no parent
				return QModelIndex();
		}

		int LogData::rowCount(const QModelIndex& parent) const
		{
			Q_UNUSED(parent)
				return _Data.size();
		}

		int LogData::columnCount(const QModelIndex& parent) const
		{
			Q_UNUSED(parent)
				return _ColumnCount;
		}

		QVariant LogData::data(const QModelIndex& index, int role) const
		{
			if (!index.isValid() || index.row() < 0 || index.row() >= _Data.size())
				return QVariant();

			if (role == Qt::DisplayRole || role == Qt::EditRole)
			{
				QVariant var;
				Row* row = _Data.at(index.row());
				switch (index.column())
				{
					case 0: var = static_cast<int>(row->WorkType()); break;
					case 1: var = static_cast<int>(row->LogType()); break;
					case 2: var = row->DateTime().toString("yy/MM/dd HH:mm:ss.zzz"); break;
					case 3: var = row->LogData(); break;
					default:
						var = QString("UNKNOWN");
				}

				return var;
			}

			return QVariant();
		}

		QVariant LogData::headerData(int section, Qt::Orientation orientation, int role) const
		{
			Q_UNUSED(section)
			Q_UNUSED(orientation)
			Q_UNUSED(role)
			return QVariant();
		}

		void LogData::clear()
		{
			for (Row* p : _Data)
				delete p;
			_Data.clear();
			while (!_DataTemp.isEmpty())
				delete _DataTemp.dequeue();
			_LastInputRow = nullptr;
			beginResetModel();
			endResetModel();
		}

		void LogData::Add(EWorkType workType, ELogType logType, const QString& message)
		{
			//bool isAdd = true;
			//if (_LastInputRow != nullptr) {
			//	if (_LastInputRow->LogData() == message) {
			//		isAdd = false;
			//	}
			//}
			
			Row* row;
			
			if (logType == ELogType::Seperator) {
				row = new Row(workType, logType, "");
			}
			else {
				row = new Row(workType, logType, message);
			}
			
			_DataTemp.enqueue(row);
			_LastInputRow = row;
			
		}

		void LogData::Add(EWorkType workType, ELogType logType, const QStringList& msgList)
		{
			int count = msgList.size();
			for (int i = 0; i < count; i++)
			{
				QString message = msgList.at(i);
				this->Add(workType, logType, message);
			}
		}

		void LogData::LogWork(EWorkType workType, ELogType logType, const QString& message)
		{
			this->Add(workType, logType, message);
		}

		void LogData::LogWork(const AwmLog& logMsg)
		{
			this->Add(logMsg.eWorkType(), logMsg.eLogType(), logMsg.Message());
		}

		void LogData::LogWork(const QList<AwmLog>& msgList)
		{
			for (auto logMsg : msgList) {
				this->Add(logMsg.eWorkType(), logMsg.eLogType(), logMsg.Message());
			}
		}

		void LogData::LogWorkList(EWorkType workType, ELogType logType, const QStringList& msgs)
		{
			this->Add(workType, logType, msgs);
		}

		void LogData::AppMsg(const QString& message)
		{
			this->Add(EWorkType::App, ELogType::Info, message);
		}

		void LogData::AppMsg(const QStringList& msgList)
		{
			this->Add(EWorkType::App, ELogType::Info, msgList);
		}

		void LogData::Python(const QStringList& msgList)
		{
			this->Add(EWorkType::Python, ELogType::Info, msgList);
		}

		void LogData::Python(const QString& message)
		{
			// Msg format :   [[ {tag] ] | {func} | {msg}
		
			// Parse tag, func, msg
			QString tag, func, msg;
		
			// Split by '|' separator
			QStringList parts = message.split('|', Qt::KeepEmptyParts);
		
			if (parts.size() >= 3)
			{
				// Extract tag (remove brackets and trim)
				QString tagPart = parts[0].trimmed();
				if (tagPart.startsWith("[[") && tagPart.endsWith("]]"))
				{
					// Format: [[tag]]
					tag = tagPart.mid(2, tagPart.length() - 4).trimmed();
				}
				else if (tagPart.startsWith("[[") && tagPart.endsWith("]"))
				{
					// Format: [[tag] (mismatched brackets)
					tag = tagPart.mid(2, tagPart.length() - 3).trimmed();
				}
				else if (tagPart.startsWith("[") && tagPart.endsWith("]"))
				{
					// Format: [tag]
					tag = tagPart.mid(1, tagPart.length() - 2).trimmed();
				}
				else
				{
					tag = tagPart;
				}
			
				// Extract func (trim whitespace)
				func = parts[1].trimmed();
			
				// Extract msg (trim whitespace)
				msg = parts[2].trimmed();
			}
			else if (parts.size() == 2)
			{
				// Format: {func} | {msg} (no tag)
				func = parts[0].trimmed();
				msg = parts[1].trimmed();
			}
			else
			{
				// No parsing possible, use whole message as msg
				msg = message;
			}
		
			// Print debug messages
			ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");
		
			if ( (tag.length() > 0) && (func.length()>0)) {
				if (tag == LOG_TAG_SYSTEM) {
					this->Add(EWorkType::Python, ELogType::Info, func + " | " + msg);
				}
			}
		
		}

		void LogData::Simulator(const QString& message)
		{
			//QString tag, func, msg;

			//this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			//// Print debug messages
			////ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			//if ((tag.length() > 0) && (func.length() > 0)) {
			//	if (tag == LOG_TAG_SYSTEM) {
			//		this->Add(ELogDataType::Simulator_Info, msg);
			//	}
			//	else if (tag == LOG_TAG_INFO) {
			//		this->Add(ELogDataType::Simulator_Info, msg);
			//	}
			//	else if (tag == LOG_TAG_ERROR) {
			//		this->Add(ELogDataType::Simulator_Error, msg);
			//	}
			//}
		}

		void LogData::SimulatorCompile(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			// Print debug messages
			//ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			if ((tag.length() > 0) && (func.length() > 0)) {
				if (tag == LOG_TAG_ERROR) {
					this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_SYSTEM) {
					this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_INFO) {
					this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
				}
			}
			else {
				//this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
			}
		}

		void LogData::SimulatorRun(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			// Print debug messages
			//ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			if ((tag.length() > 0) && (func.length() > 0)) {
				if (tag == LOG_TAG_ERROR) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_SYSTEM) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_INFO) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_WARNING) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Warning, msg);
				}
				else if (tag == LOG_TAG_EXCEPTION) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Exception, msg);
				}
				else if (tag == LOG_TAG_PASS) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_FAIL) {
					this->Add(EWorkType::Simulation_TestCaseRegression, ELogType::Error, msg);
				}
			}
			else {
				//this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
			}
		}

		void LogData::SimulatorMakeTestBench(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			// Print debug messages
			//ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			if ((tag.length() > 0) && (func.length() > 0)) {
				if (tag == LOG_TAG_ERROR) {
					this->Add(EWorkType::Simulation_MakeTestBench, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_SYSTEM) {
					this->Add(EWorkType::Simulation_MakeTestBench, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_INFO) {
					this->Add(EWorkType::Simulation_MakeTestBench, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_WARNING) {
					this->Add(EWorkType::Simulation_MakeTestBench, ELogType::Warning, msg);
				}
			}
			else {
				//this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
			}
		}

		void LogData::SimulatorSyncRemoteProject(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			// Print debug messages
			//ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			if ((tag.length() > 0) && (func.length() > 0)) {
				if (tag == LOG_TAG_ERROR) {
					this->Add(EWorkType::Simulation_SyncRemoteProject, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_SYSTEM) {
					this->Add(EWorkType::Simulation_SyncRemoteProject, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_INFO) {
					this->Add(EWorkType::Simulation_SyncRemoteProject, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_EXCEPTION) {
					this->Add(EWorkType::Simulation_SyncRemoteProject, ELogType::Exception, msg);
				}
			}
			else {
				//this->Add(EWorkType::Simulation_TestCaseBuild, ELogType::Info, msg);
			}
		}

		void LogData::SimulatorBuildAndRunTestCase(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			EWorkType workType;
			if (func == "Make TestBench") {
				workType = EWorkType::Simulation_MakeTestBench;
			}
			else if (func == "Compile C") {
				workType = EWorkType::Simulation_TestCaseBuild;
			}
			else if (func == "Run") {
				workType = EWorkType::Simulation_TestCaseRegression;
			}
			else if (func == "Sync Remote Project") {
				workType = EWorkType::Simulation_SyncRemoteProject;
			}
			
			if ((tag.length() > 0) && (func.length() > 0)) {
				if (tag == LOG_TAG_ERROR) {
					this->Add(workType, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_SYSTEM) {
					this->Add(workType, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_INFO) {
					this->Add(workType, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_WARNING) {
					this->Add(workType, ELogType::Warning, msg);
				}
				else if (tag == LOG_TAG_EXCEPTION) {
					this->Add(workType, ELogType::Exception, msg);
				}
			}
		}


		void LogData::Notice(const QString& message)
		{
			this->Add(EWorkType::App, ELogType::Info, message);
		}

		void LogData::Error(const QString& message)
		{
			this->Add(EWorkType::App, ELogType::Error, message);
		}

		void LogData::Undefined(const QString& message)
		{
			this->Add(EWorkType::App, ELogType::Undefined, message);
		}

		void LogData::GlobalLibraryNewBus(const QString& message)
		{
			QString tag, func, msg;

			this->ParsingTagFuncMsg(message, &tag, &func, &msg);

			// Print debug messages
			//ALOGD("Parsed message - tag: [" << tag << "], func: [" << func << "], msg: [" << msg << "]");

			if ((tag.length() > 0) && (func.length() > 0)) {

				if ((tag == LOG_TAG_SYSTEM) || (tag == LOG_TAG_INFO)) {
					this->Add(EWorkType::GlobalLibrary_NewBus, ELogType::Info, msg);
				}
				else if (tag == LOG_TAG_ERROR) {
					this->Add(EWorkType::GlobalLibrary_NewBus, ELogType::Error, msg);
				}
				else if (tag == LOG_TAG_WARNING) {
					this->Add(EWorkType::GlobalLibrary_NewBus, ELogType::Warning, msg);
				}
				else if (tag == LOG_TAG_EXCEPTION) {
					this->Add(EWorkType::GlobalLibrary_NewBus, ELogType::Exception, msg);
				}
				else {
					Q_ASSERT(false);
				}
			}
		}

		void LogData::slotSystemDispatchTimer()
		{
			int count = _DataTemp.size();
			if (count == 0)
				return;

			// Limit to maximum 10 items per timer tick
			const int MAX_ITEMS_PER_TICK = 50;
			int itemsToAdd = qMin(count, MAX_ITEMS_PER_TICK);

			int row = _Data.size();
			int endRow = row + itemsToAdd - 1;
			beginInsertRows(QModelIndex(), row, endRow);

			// Dequeue items from queue and add to _Data
			for (int i = 0; i < itemsToAdd; i++)
			{
				_Data.append(_DataTemp.dequeue());
			}

			endInsertRows();
		}

		void LogData::ParsingTagFuncMsg(const QString& message, QString* retTag, QString* retFunc, QString* retMsg)
		{
			// Msg format :   [[ {tag] ] | {func} | {msg}

			// Parse tag, func, msg
			QString tag, func, msg;

			// Split by '|' separator
			QStringList parts = message.split('|', Qt::KeepEmptyParts);

			if (parts.size() >= 3)
			{
				// Extract tag (remove brackets and trim)
				QString tagPart = parts[0].trimmed();
				if (tagPart.startsWith("[[") && tagPart.endsWith("]]"))
				{
					// Format: [[tag]]
					tag = tagPart.mid(2, tagPart.length() - 4).trimmed();
				}
				else if (tagPart.startsWith("[[") && tagPart.endsWith("]"))
				{
					// Format: [[tag] (mismatched brackets)
					tag = tagPart.mid(2, tagPart.length() - 3).trimmed();
				}
				else if (tagPart.startsWith("[") && tagPart.endsWith("]"))
				{
					// Format: [tag]
					tag = tagPart.mid(1, tagPart.length() - 2).trimmed();
				}
				else
				{
					tag = tagPart;
				}

				// Extract func (trim whitespace)
				func = parts[1].trimmed();

				// Extract msg (trim whitespace)
				msg = parts[2].trimmed();
			}
			else if (parts.size() == 2)
			{
				// Format: {func} | {msg} (no tag)
				func = parts[0].trimmed();
				msg = parts[1].trimmed();
			}
			else
			{
				// No parsing possible, use whole message as msg
				msg = message;
			}

			*retTag = tag;
			*retFunc = func;
			*retMsg = msg;
		}

	} // end of 'namespace TextArea'

} // end of 'namespace AL_Model'

