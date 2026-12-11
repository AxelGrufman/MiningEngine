#include "DebounceTimer.h"

DebounceTimer::DebounceTimer(std::chrono::milliseconds delay)
    : delay(delay)
{
}

void DebounceTimer::signal()
{
    lastSignalTime = std::chrono::steady_clock::now();
}

bool DebounceTimer::isReady()
{
    if (!lastSignalTime)
        return false;

    if (std::chrono::steady_clock::now() - *lastSignalTime < delay)
        return false;

    lastSignalTime.reset();

    return true;
}