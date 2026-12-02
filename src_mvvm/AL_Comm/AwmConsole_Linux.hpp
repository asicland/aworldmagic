#pragma once

#include <QByteArray>
#include <QRecursiveMutex>
#include <QString>

class AwmConsole_LinuxTerminalHost;

class AL_COMM_EXPORT AwmConsole_Linux : public AwmConsole {

private:
    AwmConsole_LinuxTerminalHost* _TerminalHost = nullptr;
    QString _FifoPath;
    int _WriteFd = -1;
    bool _IsShown = false;
    bool _ClosingByApp = false;
    QRecursiveMutex _PrintMutex;
    QByteArray _PendingOutput;

    bool EnsureFifo();
    bool OpenWriteEnd();
    void CloseWriteEnd();
    bool LaunchTerminal();
    void StopTerminal();
    void CleanupTerminal();
    void OnTerminalExited();
    void InvalidateConsoleState();
    bool WriteAll(const char* data, qsizetype size);
    void FlushPendingOutput();
    void StartHealthMonitor();
    void StopHealthMonitor();
    void PollFifoReaderHealth();

public:
    AwmConsole_Linux();
    ~AwmConsole_Linux() override;

    void Show() override final;
    void Hide() override final;
    void Print(const QString& msg) override final;
    void PrintBytes(const QByteArray& data) override final;
    void ClearScreen() override final;
};
