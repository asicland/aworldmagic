#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/AwmConsole.h>
#include "AwmConsole_LinuxStdio.h"

#if (AWM_OS == AWM_OS_LINUX)

#include <unistd.h>

#include <QByteArray>
#include <QList>
#include <QString>
#include <QtLogging>

namespace
{
    constexpr const char* kClearScreenAnsi = "\033[2J\033[H";

    bool IsStdoutTty()
    {
        return ::isatty(STDOUT_FILENO) == 1;
    }

    void WriteToStdio(const QByteArray& data)
    {
        if (data.isEmpty()) {
            return;
        }

        const QByteArray normalized = data.endsWith('\n') ? data : (data + '\n');
        const QList<QByteArray> lines = normalized.split('\n');

        for (const QByteArray& line : lines) {
            if (line.isEmpty()) {
                continue;
            }

            qInfo().noquote() << QString::fromLocal8Bit(line);
        }
    }
}

void AwmConsole_LinuxStdio::Show()
{
    // Linux stdio console is always the invoking terminal; no separate window.
}

void AwmConsole_LinuxStdio::Hide()
{
    // No-op on Linux stdio backend.
}

void AwmConsole_LinuxStdio::Print(const QString& msg)
{
    if (msg.isEmpty()) {
        return;
    }

    qInfo().noquote() << msg;
}

void AwmConsole_LinuxStdio::PrintBytes(const QByteArray& data)
{
    WriteToStdio(data);
}

void AwmConsole_LinuxStdio::ClearScreen()
{
    /* 
    if (!IsStdoutTty()) {
        static bool warned = false;
        if (!warned) {
            qWarning() << "AwmConsole_LinuxStdio: ClearScreen skipped (stdout is not a TTY)";
            warned = true;
        }
        return;
    }

    qInfo().noquote() << kClearScreenAnsi;
    */
}

#else

void AwmConsole_LinuxStdio::Show() {}
void AwmConsole_LinuxStdio::Hide() {}
void AwmConsole_LinuxStdio::Print(const QString&) {}
void AwmConsole_LinuxStdio::PrintBytes(const QByteArray&) {}
void AwmConsole_LinuxStdio::ClearScreen() {}

#endif
