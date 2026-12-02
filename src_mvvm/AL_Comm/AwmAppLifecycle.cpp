#include <AL_Comm/BuildOptions.h>

#include <AL_Comm/AwmAppLifecycle.h>



static std::atomic<bool> _ApplicationShuttingDown{ false };

bool AwmAppLifecycle::IsApplicationShuttingDown()
{
    return _ApplicationShuttingDown.load(std::memory_order_acquire);
}

bool AwmAppLifecycle::RequestApplicationShutdown()
{
    return !_ApplicationShuttingDown.exchange(true, std::memory_order_acq_rel);
}

void AwmAppLifecycle::WaitForFutureWatcherWithTimeout(QFutureWatcherBase* watcher, int timeoutMs)
{
    if (watcher == nullptr || !watcher->isRunning())
    {
        return;
    }

    QEventLoop loop;
    QObject::connect(watcher, &QFutureWatcherBase::finished, &loop, &QEventLoop::quit);
    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start(timeoutMs);
    loop.exec();
}
