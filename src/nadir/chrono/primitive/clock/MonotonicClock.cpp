#include "MonotonicClock.hpp"
#include "../../../../../common/CommonMacro.hpp"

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

            namespace {
                #ifdef _WIN32
                    auto queryFrequency() -> u64 {
                        static const u64 frequency = []() -> u64 {
                            LARGE_INTEGER value;
                            const BOOL result = QueryPerformanceFrequency(&value);
                            MACRO_ENFORCE(result != 0);

                            return (u64) value.QuadPart;
                        }();

                        MACRO_ENFORCE(frequency > 0);

                        return frequency;
                    }
                    auto convertTicksToNanoseconds(const u64 inTicks, const u64 inFrequency) -> u64 {
                        MACRO_ENFORCE(inFrequency > 0);

                        return ((inTicks / inFrequency) * NANOSECONDS_PER_SECOND) + (((inTicks % inFrequency) * NANOSECONDS_PER_SECOND) / inFrequency);
                    }
                #endif
            }
        }
    }


    namespace MonotonicClock {
        auto nowns() -> u64 {
            #ifdef _WIN32
                LARGE_INTEGER counter;
                const BOOL result = QueryPerformanceCounter(&counter);
                MACRO_ENFORCE(result != 0);

                return Internal::convertTicksToNanoseconds((u64) counter.QuadPart, Internal::queryFrequency());
            #else
                struct timespec ts;
                const int result = clock_gettime(CLOCK_MONOTONIC, &ts);
                MACRO_ENFORCE(result == 0);

                return (((u64) ts.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) ts.tv_nsec);
            #endif
        }
        auto nowus() -> u64 {
            return MonotonicClock::nowns() / Internal::NANOSECONDS_PER_MICROSECOND;
        }
        auto nowms() -> u64 {
            return MonotonicClock::nowns() / Internal::NANOSECONDS_PER_MILLISECOND;
        }

        auto resolutionNs() -> u64 {
            #ifdef _WIN32
                return Internal::NANOSECONDS_PER_SECOND / Internal::queryFrequency();
            #else
                struct timespec resolution;
                const int result = clock_getres(CLOCK_MONOTONIC, &resolution);
                MACRO_ENFORCE(result == 0);

                return (((u64) resolution.tv_sec) * Internal::NANOSECONDS_PER_SECOND) + ((u64) resolution.tv_nsec);
            #endif
        }
    }
}