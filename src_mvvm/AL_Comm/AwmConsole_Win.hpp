#pragma once

class AL_COMM_EXPORT AwmConsole_Win : public AwmConsole {

public:
	void Show() override final;
	void Hide() override final;
	void Print(const QString& msg) override final;
	void ClearScreen() override final;
};