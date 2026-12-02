#pragma once

#include <AL_Comm/AwmConsole.h>

class AL_COMM_EXPORT AwmConsole_LinuxStdio : public AwmConsole {

public:
    void Show() override final;
    void Hide() override final;
    void Print(const QString& msg) override final;
    void PrintBytes(const QByteArray& data) override final;
    void ClearScreen() override final;
};
