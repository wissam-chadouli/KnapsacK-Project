#pragma once
#include <chrono>
#include <cstddef>
#include <stdexcept>

struct Stop { const char* reason; };
struct Budget {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start = Clock::now();
    long long ms;
    std::size_t bytes;
    unsigned long long steps = 0;
    Budget(long long duration, std::size_t memory):ms(duration),bytes(memory){}
    double elapsed() const {
        return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
    }
    void tick() {
        if ((++steps % 128 == 0) && ms && elapsed() >= ms)
            throw Stop{"TIMEOUT"};
    }
};
inline thread_local Budget* active = nullptr;
inline void tick() { if (active) active->tick(); }
#include <cstdint>
inline size_t peakBytes=0,peakStates=0,baseAddr=0;
inline void recordPeak(size_t n,size_t bytes){
 if(n>peakStates)peakStates=n;
 if(bytes>peakBytes)peakBytes=bytes;
}
