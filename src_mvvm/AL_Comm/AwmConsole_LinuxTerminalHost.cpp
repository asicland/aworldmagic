#include <AL_Comm/BuildOptions.h>

#include "AwmConsole_LinuxTerminalHost.hpp"

#if (AWM_OS==AWM_OS_LINUX)

namespace
{
    constexpr const char* kConsoleTitle = "AWorldMagic Console";
}

AwmConsole_LinuxTerminalHost::AwmConsole_LinuxTerminalHost(QObject* parent)
    : QObject(parent)
{
    _HealthTimer.setTimerType(Qt::CoarseTimer);
    connect(&_HealthTimer, &QTimer::timeout, this, [this]() {
        if (_HealthCheckCallback) {
            _HealthCheckCallback();
        }
    });

    connect(&_Process, &QProcess::finished, this,
        [this](int exitCode, QProcess::ExitStatus exitStatus) {
            _ViewerActive = false;
            ALOGD(QStringLiteral("gnome-terminal process finished exitCode=%1 exitStatus=%2")
                .arg(exitCode)
                .arg(exitStatus == QProcess::NormalExit
                    ? QStringLiteral("NormalExit")
                    : QStringLiteral("CrashExit")));
            if (_ExitCallback) {
                _ExitCallback();
            }
        });
}

void AwmConsole_LinuxTerminalHost::SetExitCallback(std::function<void()> callback)
{
    _ExitCallback = std::move(callback);
}

bool AwmConsole_LinuxTerminalHost::LaunchViewer(const QString& fifoPath)
{
    if (_Process.state() != QProcess::NotRunning) {
        if (_ViewerActive) {
            return true;
        }

        _Process.waitForFinished(0);
        if (_Process.state() != QProcess::NotRunning) {
            _Process.kill();
            _Process.waitForFinished(1000);
        }
    }

    _ViewerActive = true;
    _FifoPath = fifoPath;
    const QString shellCmd = QStringLiteral("exec cat '%1'").arg(_FifoPath);

    _Process.start(QStringLiteral("gnome-terminal"), {
        QStringLiteral("--wait"),
        QStringLiteral("--title=%1").arg(QString::fromLatin1(kConsoleTitle)),
        QStringLiteral("--"),
        QStringLiteral("bash"),
        QStringLiteral("-c"),
        shellCmd,
    });

    if (!_Process.waitForStarted(5000)) {
        qWarning() << "AwmConsole_LinuxTerminalHost: gnome-terminal failed to start:"
                   << _Process.errorString();
        return false;
    }

    ALOGD(QStringLiteral("gnome-terminal started pid=%1 fifo=%2")
        .arg(_Process.processId())
        .arg(_FifoPath));
    return true;
}

void AwmConsole_LinuxTerminalHost::StopViewer()
{
    _ViewerActive = false;

    if (_Process.state() == QProcess::NotRunning) {
        return;
    }

    ALOGD(QStringLiteral("gnome-terminal stop requested pid=%1").arg(_Process.processId()));
    _Process.terminate();
    if (!_Process.waitForFinished(2000)) {
        _Process.kill();
        _Process.waitForFinished(1000);
    }
}

bool AwmConsole_LinuxTerminalHost::IsViewerRunning() const
{
    return _ViewerActive && _Process.state() != QProcess::NotRunning;
}

void AwmConsole_LinuxTerminalHost::NotifyFifoReaderClosed()
{
    _ViewerActive = false;
}

void AwmConsole_LinuxTerminalHost::StartHealthPoll(
    int intervalMs, std::function<void()> callback)
{
    _HealthCheckCallback = std::move(callback);
    _HealthTimer.setInterval(intervalMs);
    if (!_HealthTimer.isActive()) {
        _HealthTimer.start();
        ALOGD(QStringLiteral("FIFO reader health poll started intervalMs=%1").arg(intervalMs));
    }
}

void AwmConsole_LinuxTerminalHost::StopHealthPoll()
{
    if (_HealthTimer.isActive()) {
        _HealthTimer.stop();
        ALOGD(QStringLiteral("FIFO reader health poll stopped"));
    }
    _HealthCheckCallback = nullptr;
}

#endif
