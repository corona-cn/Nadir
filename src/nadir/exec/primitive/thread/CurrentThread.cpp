#include "CurrentThread.hpp"

#include <assert.h>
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
    auto CurrentThread_sleep(const struct chrono::primitive::Duration inDuration) -> void {
        assert(inDuration.nanoseconds >= 0);
        if (inDuration.nanoseconds <= 0) {
            return;
        }

        #ifdef _WIN32
            Sleep((DWORD) ((inDuration.nanoseconds + 999999) / 1000000));
        #else
            struct timespec ts;
            ts.tv_sec = (time_t) (inDuration.nanoseconds / 1000000000);
            ts.tv_nsec = (long) (inDuration.nanoseconds % 1000000000);
            nanosleep(&ts, nullptr);
        #endif
    }
}