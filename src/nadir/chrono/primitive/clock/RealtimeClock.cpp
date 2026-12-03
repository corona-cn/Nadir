#include "RealtimeClock.hpp"

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT \
            0x0602
    #endif

    #include <windows.h>
#else
    #include <time.h>
#endif

namespace Nadir::src::chrono::primitive::clock {
    namespace {
        namespace Internal {
            namespace {
                constexpr u64 NANOSECONDS_PER_MICROSECOND = 1000ULL;
                constexpr u64 NANOSECONDS_PER_MILLISECOND = 1000000ULL;
                constexpr u64 NANOSECONDS_PER_SECOND = 1000000000ULL;
                constexpr u64 NANOSECONDS_PER_FILETIME_TICK = 100ULL;
                constexpr u64 UNIX_EPOCH_OFFSET_IN_FILETIME_TICKS = 116444736000000000ULL;
            }
        }
    }

    auto RealtimeClock_nowns() -> u64 {
        #ifdef _WIN32
            FILETIME fileTime;
            GetSystemTimePreciseAsFileTime(&fileTime);

            ULARGE_INTEGER value;
            value.LowPart = fileTime.dwLowDateTime;
            value.HighPart = fileTime.dwHighDateTime;

            return (((u64) value.QuadPart) - Internal::UNIX_EPOCH_OFFSET_IN_FILETIME_TICKS) * Internal::NANOSECONDS_PER_FILETIME_TICK;
        #else
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);

            return (((u64) ts.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) ts.tv_nsec);
        #endif
    }
    auto RealtimeClock_nowus() -> u64 {
        return RealtimeClock_nowns() / Internal::NANOSECONDS_PER_MICROSECOND;
    }
    auto RealtimeClock_nowms() -> u64 {
        return RealtimeClock_nowns() / Internal::NANOSECONDS_PER_MILLISECOND;
    }
}