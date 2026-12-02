#pragma once

#include <functional>

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTimer>

// Owns QProcess on the GUI/main thread. Worker threads must not touch QProcess directly.
class AwmConsole_LinuxTerminalHost final : public QObject {
public:
    explicit AwmConsole_LinuxTerminalHost(QObject* parent = nullptr);

    bool LaunchViewer(const QString& fifoPath);
    void StopViewer();
    bool IsViewerRunning() const;
    void SetExitCallback(std::function<void()> callback);
    void NotifyFifoReaderClosed();
    void StartHealthPoll(int intervalMs, std::function<void()> callback);
    void StopHealthPoll();

private:
    QProcess _Process;
    QTimer _HealthTimer;
    QString _FifoPath;
    std::function<void()> _ExitCallback;
    std::function<void()> _HealthCheckCallback;
    bool _ViewerActive = false;
};
