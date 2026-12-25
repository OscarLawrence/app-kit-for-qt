#include "FocusClock.h"

#include <QDateTime>
#include <QFile>

#if defined(Q_OS_LINUX)
#include <time.h>
#elif defined(Q_OS_DARWIN)
#include <mach/mach_time.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#elif defined(Q_OS_WIN)
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0602
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <chrono>
#endif

qint64 SystemClock::wallClockMs() const
{
    return QDateTime::currentMSecsSinceEpoch();
}

qint64 SystemClock::monotonicMs() const
{
#if defined(Q_OS_LINUX)
    timespec now{};
    if (::clock_gettime(CLOCK_BOOTTIME, &now) == 0)
        return qint64(now.tv_sec) * 1000 + now.tv_nsec / 1000000;
    return QDateTime::currentMSecsSinceEpoch();
#elif defined(Q_OS_DARWIN)
    static const mach_timebase_info_data_t timebase = [] {
        mach_timebase_info_data_t info{};
        mach_timebase_info(&info);
        return info;
    }();
    const quint64 ticks = mach_continuous_time();
    return qint64((ticks * timebase.numer / timebase.denom) / 1000000);
#elif defined(Q_OS_WIN)
    ULONGLONG ticks = 0;
    QueryInterruptTime(&ticks);
    return qint64(ticks / 10000ULL);
#else
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
#endif
}

QString SystemClock::bootId() const
{
#if defined(Q_OS_LINUX)
    QFile file(QStringLiteral("/proc/sys/kernel/random/boot_id"));
    if (file.open(QIODevice::ReadOnly)) {
        const QString id = QString::fromLatin1(file.readAll()).trimmed();
        if (!id.isEmpty())
            return id;
    }
    return {};
#elif defined(Q_OS_DARWIN)
    timeval boot{};
    size_t size = sizeof(boot);
    if (sysctlbyname("kern.boottime", &boot, &size, nullptr, 0) == 0)
        return QString::number(static_cast<qlonglong>(boot.tv_sec));
    return {};
#else
    return {};
#endif
}
