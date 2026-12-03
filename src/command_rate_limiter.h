#ifndef COMMAND_RATE_LIMITER_H
#define COMMAND_RATE_LIMITER_H

#include <chrono>

class CommandRateLimiter {
private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point lastCommand;
    std::chrono::milliseconds interval;
    bool firstCommand = true;

public:
    explicit CommandRateLimiter(int intervalMs = 50)
        : interval(intervalMs > 0 ? intervalMs : 1) {}

    bool canSendCommand() {
        auto now = Clock::now();

        if (firstCommand || now - lastCommand >= interval) {
            lastCommand = now;
            firstCommand = false;
            return true;
        }

        return false;
    }

    void reset() {
        firstCommand = true;
    }
};

#endif
