#pragma once

class AL_COMM_EXPORT AwmLog
{
public:
	EWorkType _WorkType;
	ELogType _LogType;
	QString _Message;

public:
	AwmLog(EWorkType workType, ELogType logType, const QString& msg);
	AwmLog(EWorkType workType, ELogType logType);
	AwmLog(EWorkType workType);

	EWorkType eWorkType() const;
	ELogType eLogType() const ;
	const QString& Message() const;
};