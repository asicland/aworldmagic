#pragma once

#include <AL_Comm/BuildOptionsH.h>

class QFutureWatcherBase;

// Application shutdown flag for background library scans (no QObject dependency).
class AL_COMM_EXPORT AwmAppLifecycle
{
public:
    static bool IsApplicationShuttingDown();
    // Returns true when shutdown was requested for the first time.
    static bool RequestApplicationShutdown();

    // Wait until watcher finishes or timeoutMs elapses (Qt 6 has no timed waitForFinished).
    static void WaitForFutureWatcherWithTimeout(QFutureWatcherBase* watcher, int timeoutMs);
};
