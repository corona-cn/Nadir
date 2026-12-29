#include "RealtimeClock.hpp"
#include "../../../../../common/CommonMacro.hpp"

#ifdef _WIN32
    #if defined(_WIN32_WINNT) && (_WIN32_WINNT < 0x0602)
        #error "_WIN32_WINNT must be 0x0602 or later (Windows 8 or later)."
    #endif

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


    namespace RealtimeClock {
        auto nowns() -> u64 {
            #ifdef _WIN32
                FILETIME fileTime;
                GetSystemTimePreciseAsFileTime(&fileTime);

                ULARGE_INTEGER value;
                value.LowPart = fileTime.dwLowDateTime;
                value.HighPart = fileTime.dwHighDateTime;

                MACRO_ENFORCE(value.QuadPart >= Internal::UNIX_EPOCH_OFFSET_IN_FILETIME_TICKS);

                return (((u64) value.QuadPart) - Internal::UNIX_EPOCH_OFFSET_IN_FILETIME_TICKS) * Internal::NANOSECONDS_PER_FILETIME_TICK;
            #else
                struct timespec ts;
                const int result = clock_gettime(CLOCK_REALTIME, &ts);
                MACRO_ENFORCE(result == 0);
                MACRO_ENFORCE(ts.tv_sec >= 0);

                return (((u64) ts.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) ts.tv_nsec);
            #endif
        }
        auto nowus() -> u64 {
            return RealtimeClock::nowns() / Internal::NANOSECONDS_PER_MICROSECOND;
        }
        auto nowms() -> u64 {
            return RealtimeClock::nowns() / Internal::NANOSECONDS_PER_MILLISECOND;
        }

        auto resolutionNs() -> u64 {
            #ifdef _WIN32
                return Internal::NANOSECONDS_PER_FILETIME_TICK;
            #else
                struct timespec resolution;
                const int result = clock_getres(CLOCK_REALTIME, &resolution);
                MACRO_ENFORCE(result == 0);

                return (((u64) resolution.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) resolution.tv_nsec);
            #endif
        }
    }
}