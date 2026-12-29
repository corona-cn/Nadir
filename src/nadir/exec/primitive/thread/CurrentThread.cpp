#include "CurrentThread.hpp"
#include "../../../../../common/CommonMacro.hpp"
#include "../../../chrono/primitive/MonotonicInstant.hpp"

#include <errno.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
    #include <sched.h>
    #include <time.h>
#endif

namespace Nadir::src::exec::primitive::thread {
    namespace CurrentThread {
        auto id() -> u64 {
            #ifdef _WIN32
                return (u64) GetCurrentThreadId();
            #else
                MACRO_ENFORCE(sizeof(pthread_t) <= sizeof(u64));

                const pthread_t self = pthread_self();
                u64 id = 0;
                memcpy(&id, &self, sizeof(pthread_t));
                return id;
            #endif
        }

        auto yield() -> void {
            #ifdef _WIN32
                SwitchToThread();
            #else
                sched_yield();
            #endif
        }
        auto sleepFor(const struct chrono::primitive::Duration inDuration) -> void {
            MACRO_ENFORCE(inDuration.nanoseconds >= 0);

            i64 remaining = inDuration.nanoseconds;
            while (remaining > 0) {
                const i64 chunk = (remaining > 86400000000000LL) ? 86400000000000LL : remaining;

                #ifdef _WIN32
                    Sleep((DWORD) ((chunk / 1000000) + (((chunk % 1000000) != 0) ? 1 : 0)));
                #else
                    struct timespec ts;
                    ts.tv_sec = (time_t) (chunk / 1000000000);
                    ts.tv_nsec = (long) (chunk % 1000000000);

                    while (nanosleep(&ts, &ts) != 0) {
                        MACRO_ENFORCE(errno == EINTR);
                    }
                #endif

                remaining -= chunk;
            }
        }
        auto sleepUntil(const struct chrono::primitive::MonotonicInstant inDeadline) -> void {
            const struct chrono::primitive::MonotonicInstant now = chrono::primitive::MonotonicInstant_now();

            if (!chrono::primitive::MonotonicInstant_less(now, inDeadline)) {
                return;
            }

            CurrentThread::sleepFor(chrono::primitive::MonotonicInstant_diff(inDeadline, now));
        }
    }
}