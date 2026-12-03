#include "MonotonicClock.hpp"

#ifdef _WIN32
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
            }

            #ifdef _WIN32
                auto queryFrequency() -> u64 {
                    static const u64 frequency = []() -> u64 {
                        LARGE_INTEGER value;
                        QueryPerformanceFrequency(&value);
                        return (u64) value.QuadPart;
                    }();

                    return frequency;
                }
                auto convertTicksToNanoseconds(const u64 inTicks, const u64 inFrequency) -> u64 {
                    return ((inTicks / inFrequency) * NANOSECONDS_PER_SECOND) + (((inTicks % inFrequency) * NANOSECONDS_PER_SECOND) / inFrequency);
                }
            #endif
        }
    }

    auto MonotonicClock_nowns() -> u64 {
        #ifdef _WIN32
            LARGE_INTEGER counter;
            QueryPerformanceCounter(&counter);

            return Internal::convertTicksToNanoseconds((u64) counter.QuadPart, Internal::queryFrequency());
        #else
            struct timespec ts;
            clock_gettime(CLOCK_MONOTONIC, &ts);

            return (((u64) ts.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) ts.tv_nsec);
        #endif
    }
    auto MonotonicClock_nowus() -> u64 {
        return MonotonicClock_nowns() / Internal::NANOSECONDS_PER_MICROSECOND;
    }
    auto MonotonicClock_nowms() -> u64 {
        return MonotonicClock_nowns() / Internal::NANOSECONDS_PER_MILLISECOND;
    }

    auto MonotonicClock_resolutionns() -> u64 {
        #ifdef _WIN32
            return Internal::NANOSECONDS_PER_SECOND / Internal::queryFrequency();
        #else
            struct timespec resolution;
            clock_getres(CLOCK_MONOTONIC, &resolution);

            return (((u64) resolution.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) resolution.tv_nsec);
        #endif
    }
}