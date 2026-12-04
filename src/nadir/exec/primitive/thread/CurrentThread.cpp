#include "CurrentThread.hpp"

#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
    #include <sched.h>
    #include <time.h>
#endif

namespace Nadir::src::exec::primitive::thread {
    auto CurrentThread_id() -> u64 {
        #ifdef _WIN32
            return (u64) GetCurrentThreadId();
        #else
            const pthread_t self = pthread_self();
            u64 id = 0;
            memcpy(&id, &self, sizeof(pthread_t) < sizeof(u64) ? sizeof(pthread_t) : sizeof(u64));
            return id;
        #endif
    }

    auto CurrentThread_yield() -> void {
        #ifdef _WIN32
            SwitchToThread();
        #else
            sched_yield();
        #endif
    }
    auto CurrentThread_sleepms(const u64 inMilliseconds) -> void {
        #ifdef _WIN32
            Sleep((DWORD) inMilliseconds);
        #else
            struct timespec ts;
            ts.tv_sec = (time_t) (inMilliseconds / 1000ULL);
            ts.tv_nsec = (long) ((inMilliseconds % 1000ULL) * 1000000ULL);
            nanosleep(&ts, nullptr);
        #endif
    }
}