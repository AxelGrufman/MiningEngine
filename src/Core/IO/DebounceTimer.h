#pragma once

#include <chrono>
#include <optional>

class DebounceTimer
{
public:
    explicit DebounceTimer(std::chrono::milliseconds delay);

    void signal();
    bool isReady();

private:
    std::chrono::milliseconds delay;
    std::optional<std::chrono::steady_clock::time_point> lastSignalTime;
};