#include "CurrentThread.hpp"

#include <assert.h>
#include <errno.h>
#include <stdlib.h>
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
            if (sizeof(pthread_t) > sizeof(u64)) {
                assert(false);
                abort();
            }

            const pthread_t self = pthread_self();
            u64 id = 0;
            memcpy(&id, &self, sizeof(pthread_t));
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
        if (inDuration.nanoseconds < 0) {
            assert(false);
            abort();
        }

        i64 remaining = inDuration.nanoseconds;
        while (remaining > 0) {
            const i64 chunk = remaining > 86400000000000LL ? 86400000000000LL : remaining;

            #ifdef _WIN32
                Sleep((DWORD) (chunk / 1000000 + (chunk % 1000000 != 0 ? 1 : 0)));
            #else
                struct timespec ts;
                ts.tv_sec = (time_t) (chunk / 1000000000);
                ts.tv_nsec = (long) (chunk % 1000000000);

                while (nanosleep(&ts, &ts) != 0) {
                    if (errno != EINTR) {
                        assert(false);
                        abort();
                    }
                }
            #endif

            remaining -= chunk;
        }
    }
}