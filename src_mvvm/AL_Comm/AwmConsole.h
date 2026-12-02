#pragma once

#include <QByteArray>
#include <QString>

class AL_COMM_EXPORT AwmConsole {

public:
	static void CreateInst();
	static AwmConsole* GetInst();

public:
	explicit AwmConsole();
	virtual ~AwmConsole() = default;

public:
	virtual void Show() = 0;
	virtual void Hide() = 0;
	virtual void Print(const QString& msg) = 0;
	void Print(const QByteArray& data) { PrintBytes(data); }
	virtual void PrintBytes(const QByteArray& data) { Print(QString::fromLatin1(data)); }
	virtual void ClearScreen() = 0;

protected:
	void NotifyVisibilityChanged(bool visible, bool forceEmit = false);

private:
	bool _LastNotifiedVisible = false;
};
