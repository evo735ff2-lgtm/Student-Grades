#ifndef TIMER_H
#define TIMER_H

#include <chrono>

class Timer {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;

public:
    void start();
    double stop();
};

inline void Timer::start()
{
    startTime = std::chrono::high_resolution_clock::now();
}

inline double Timer::stop()
{
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;
    return elapsed.count();
}

#endif
