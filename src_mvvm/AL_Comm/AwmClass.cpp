#include <AL_Comm/BuildOptions.h>
#include <AL_Comm/AwmClass.h>


AwmLog::AwmLog(EWorkType workType, ELogType logType, const QString& msg) :
	_WorkType(workType)
	,_LogType(logType)
	,_Message(msg)
{

}

AwmLog::AwmLog(EWorkType workType, ELogType logType) :
	AwmLog(workType, logType, QStringLiteral(""))
{

}

AwmLog::AwmLog(EWorkType workType) :
	AwmLog(workType, ELogType::Seperator, QStringLiteral(""))
{

}

EWorkType AwmLog::eWorkType() const 
{
	return _WorkType;
}

ELogType AwmLog::eLogType() const 
{
	return _LogType;
}

const QString& AwmLog::Message() const
{
	return _Message;
}


