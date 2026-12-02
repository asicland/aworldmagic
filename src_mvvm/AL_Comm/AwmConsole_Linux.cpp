#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/AwmConsole.h>
#include "AwmConsole_Linux.hpp"
#include "AwmConsole_LinuxTerminalHost.hpp"

#if (AWM_OS==AWM_OS_LINUX)

#include <cerrno>
#include <cstring>

#include <fcntl.h>
#include <poll.h>
#include <sys/stat.h>
#include <unistd.h>

#include <QCoreApplication>
#include <QMetaObject>
#include <QMutexLocker>
#include <QStandardPaths>
#include <QThread>

namespace
{
    constexpr const char* kClearScreenAnsi = "\033[2J\033[H";
    constexpr int kFifoReaderHealthPollIntervalMs = 200;

    bool IsFifoReaderClosed(int writeFd)
    {
        struct pollfd pollFd {};
        pollFd.fd = writeFd;
        pollFd.events = POLLOUT;

        const int pollResult = ::poll(&pollFd, 1, 0);
        if (pollResult < 0) {
            return true;
        }

        if (pollResult > 0 && (pollFd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
            return true;
        }

        return false;
    }

    bool IsViewerRunningOnHost(AwmConsole_LinuxTerminalHost* host)
    {
        if (QThread::currentThread() == host->thread()) {
            return host->IsViewerRunning();
        }

        bool running = false;
        QMetaObject::invokeMethod(host, [host, &running]() {
            running = host->IsViewerRunning();
        }, Qt::BlockingQueuedConnection);
        return running;
    }
}

AwmConsole_Linux::AwmConsole_Linux()
{
    _TerminalHost = new AwmConsole_LinuxTerminalHost(QCoreApplication::instance());
    _TerminalHost->SetExitCallback([this]() {
        OnTerminalExited();
    });
}

AwmConsole_Linux::~AwmConsole_Linux()
{
    ALOGD(QStringLiteral("Terminal Close requested (destructor)"));
    CleanupTerminal();
}

bool AwmConsole_Linux::EnsureFifo()
{
    if (_FifoPath.isEmpty()) {
        _FifoPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation)
            + QStringLiteral("/awm_console.fifo");
    }

    const QByteArray fifoPath = _FifoPath.toLocal8Bit();
    ::unlink(fifoPath.constData());

    if (::mkfifo(fifoPath.constData(), 0600) != 0) {
        qWarning() << "AwmConsole_Linux: mkfifo failed:" << _FifoPath
                   << QString::fromLocal8Bit(std::strerror(errno));
        return false;
    }

    return true;
}

bool AwmConsole_Linux::LaunchTerminal()
{
    bool launched = false;
    if (QThread::currentThread() == _TerminalHost->thread()) {
        launched = _TerminalHost->LaunchViewer(_FifoPath);
    } else {
        QMetaObject::invokeMethod(_TerminalHost, [this, &launched]() {
            launched = _TerminalHost->LaunchViewer(_FifoPath);
        }, Qt::BlockingQueuedConnection);
    }

    if (!launched) {
        qWarning() << "AwmConsole_Linux: failed to launch gnome-terminal for" << _FifoPath;
        return false;
    }

    return true;
}

void AwmConsole_Linux::StopTerminal()
{
    if (QThread::currentThread() == _TerminalHost->thread()) {
        _TerminalHost->StopViewer();
    } else {
        QMetaObject::invokeMethod(_TerminalHost, [this]() {
            _TerminalHost->StopViewer();
        }, Qt::BlockingQueuedConnection);
    }
}

bool AwmConsole_Linux::OpenWriteEnd()
{
    CloseWriteEnd();

    const QByteArray fifoPath = _FifoPath.toLocal8Bit();
    _WriteFd = ::open(fifoPath.constData(), O_WRONLY);
    if (_WriteFd < 0) {
        qWarning() << "AwmConsole_Linux: open FIFO for write failed:" << _FifoPath
                   << QString::fromLocal8Bit(std::strerror(errno));
        return false;
    }

    return true;
}

void AwmConsole_Linux::CloseWriteEnd()
{
    if (_WriteFd >= 0) {
        ::close(_WriteFd);
        _WriteFd = -1;
    }
}

void AwmConsole_Linux::InvalidateConsoleState()
{
    bool notifyMenu = false;
    {
        QMutexLocker lock(&_PrintMutex);

        if (_IsShown && !_ClosingByApp) {
            ALOGD(QStringLiteral("Terminal closed by user (FIFO EPIPE)"));
            notifyMenu = true;
        }
        StopHealthMonitor();
        if (_TerminalHost != nullptr) {
            _TerminalHost->NotifyFifoReaderClosed();
        }
        CloseWriteEnd();
        _IsShown = false;
    }

    if (notifyMenu) {
        NotifyVisibilityChanged(false, true);
    }
}

void AwmConsole_Linux::StartHealthMonitor()
{
    auto startOnHost = [this]() {
        _TerminalHost->StartHealthPoll(kFifoReaderHealthPollIntervalMs, [this]() {
            PollFifoReaderHealth();
        });
    };

    if (QThread::currentThread() == _TerminalHost->thread()) {
        startOnHost();
    } else {
        QMetaObject::invokeMethod(_TerminalHost, startOnHost, Qt::BlockingQueuedConnection);
    }
}

void AwmConsole_Linux::StopHealthMonitor()
{
    auto stopOnHost = [this]() {
        _TerminalHost->StopHealthPoll();
    };

    if (QThread::currentThread() == _TerminalHost->thread()) {
        stopOnHost();
    } else {
        QMetaObject::invokeMethod(_TerminalHost, stopOnHost, Qt::BlockingQueuedConnection);
    }
}

void AwmConsole_Linux::PollFifoReaderHealth()
{
    bool notifyMenu = false;
    {
        QMutexLocker lock(&_PrintMutex);

        if (!_IsShown || _WriteFd < 0 || _ClosingByApp) {
            return;
        }

        if (!IsFifoReaderClosed(_WriteFd)) {
            return;
        }

        ALOGD(QStringLiteral("Terminal closed by user (FIFO reader probe)"));
        StopHealthMonitor();
        if (_TerminalHost != nullptr) {
            _TerminalHost->NotifyFifoReaderClosed();
        }
        CloseWriteEnd();
        _IsShown = false;
        notifyMenu = true;
    }

    if (notifyMenu) {
        NotifyVisibilityChanged(false, true);
    }
}

void AwmConsole_Linux::OnTerminalExited()
{
    bool notifyMenu = false;
    {
        QMutexLocker lock(&_PrintMutex);

        StopHealthMonitor();

        if (!_IsShown && _WriteFd < 0) {
            if (_ClosingByApp) {
                ALOGD(QStringLiteral("Terminal Close completed"));
                _ClosingByApp = false;
            }
            return;
        }

        if (_ClosingByApp) {
            ALOGD(QStringLiteral("Terminal Close completed"));
            _ClosingByApp = false;
        } else {
            ALOGD(QStringLiteral("Terminal closed by user"));
            notifyMenu = true;
        }

        if (_TerminalHost != nullptr) {
            _TerminalHost->NotifyFifoReaderClosed();
        }
        CloseWriteEnd();
        _IsShown = false;
    }

    if (notifyMenu) {
        NotifyVisibilityChanged(false, true);
    }
}

void AwmConsole_Linux::CleanupTerminal()
{
    {
        QMutexLocker lock(&_PrintMutex);

        StopHealthMonitor();
        CloseWriteEnd();
        _PendingOutput.clear();
        _ClosingByApp = true;
        if (_TerminalHost != nullptr) {
            _TerminalHost->NotifyFifoReaderClosed();
        }
        StopTerminal();

        if (!_FifoPath.isEmpty()) {
            const QByteArray fifoPath = _FifoPath.toLocal8Bit();
            ::unlink(fifoPath.constData());
        }

        _IsShown = false;
    }

    NotifyVisibilityChanged(false);
}

bool AwmConsole_Linux::WriteAll(const char* data, qsizetype size)
{
    qsizetype written = 0;
    while (written < size) {
        const ssize_t n = ::write(_WriteFd, data + written, static_cast<size_t>(size - written));
        if (n <= 0) {
            if (errno == EPIPE) {
                InvalidateConsoleState();
            }
            return false;
        }
        written += n;
    }
    return true;
}

void AwmConsole_Linux::FlushPendingOutput()
{
    if (_WriteFd < 0 || _PendingOutput.isEmpty()) {
        return;
    }

    if (!WriteAll(_PendingOutput.constData(), _PendingOutput.size())) {
        qWarning() << "AwmConsole_Linux: pending output write failed";
        return;
    }

    _PendingOutput.clear();
}

void AwmConsole_Linux::Show()
{
    if (qEnvironmentVariableIsEmpty("DISPLAY")) {
        qWarning() << "AwmConsole_Linux: DISPLAY is not set";
        return;
    }

    QMutexLocker lock(&_PrintMutex);

    if (_IsShown && _WriteFd >= 0 && IsViewerRunningOnHost(_TerminalHost)) {
        ALOGD(QStringLiteral("Terminal Open (reuse) writeFd=%1").arg(_WriteFd));
        StartHealthMonitor();
        FlushPendingOutput();
        NotifyVisibilityChanged(true);
        return;
    }

    if (!EnsureFifo()) {
        return;
    }

    if (!LaunchTerminal()) {
        CleanupTerminal();
        return;
    }

    if (!OpenWriteEnd()) {
        CleanupTerminal();
        return;
    }

    _IsShown = true;
    StartHealthMonitor();
    FlushPendingOutput();

    ALOGD(QStringLiteral("Terminal Open fifo=%1 writeFd=%2")
        .arg(_FifoPath)
        .arg(_WriteFd));
    NotifyVisibilityChanged(true);
}

void AwmConsole_Linux::Hide()
{
    ALOGD(QStringLiteral("Terminal Close requested (Hide)"));
    CleanupTerminal();
}

void AwmConsole_Linux::Print(const QString& msg)
{
    PrintBytes(msg.toUtf8());
}

void AwmConsole_Linux::PrintBytes(const QByteArray& data)
{
    if (data.isEmpty()) {
        return;
    }

    QMutexLocker lock(&_PrintMutex);

    if (_WriteFd < 0) {
        _PendingOutput.append(data);
        return;
    }

    if (!WriteAll(data.constData(), data.size())) {
        qWarning() << "AwmConsole_Linux: write failed";
    }
}

void AwmConsole_Linux::ClearScreen()
{
    QMutexLocker lock(&_PrintMutex);

    if (_WriteFd < 0) {
        return;
    }

    if (!WriteAll(kClearScreenAnsi, qstrlen(kClearScreenAnsi))) {
        qWarning() << "AwmConsole_Linux: ClearScreen write failed";
    }
}

#else

AwmConsole_Linux::AwmConsole_Linux() = default;
AwmConsole_Linux::~AwmConsole_Linux() = default;

bool AwmConsole_Linux::EnsureFifo() { return false; }
bool AwmConsole_Linux::LaunchTerminal() { return false; }
void AwmConsole_Linux::StopTerminal() {}
bool AwmConsole_Linux::OpenWriteEnd() { return false; }
void AwmConsole_Linux::CloseWriteEnd() {}
void AwmConsole_Linux::OnTerminalExited() {}
void AwmConsole_Linux::InvalidateConsoleState() {}
void AwmConsole_Linux::CleanupTerminal() {}
bool AwmConsole_Linux::WriteAll(const char*, qsizetype) { return false; }
void AwmConsole_Linux::FlushPendingOutput() {}

void AwmConsole_Linux::Show() {}
void AwmConsole_Linux::Hide() {}
void AwmConsole_Linux::Print(const QString&) {}
void AwmConsole_Linux::PrintBytes(const QByteArray&) {}
void AwmConsole_Linux::ClearScreen() {}

#endif
