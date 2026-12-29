#include "Machine.hpp"
#include "../../../../../common/CommonMacro.hpp"

#ifdef _WIN32
    #include <windows.h>
#elif !defined(__wasm__)
    #include <sched.h>
    #include <unistd.h>
#endif

namespace Nadir::src::exec::primitive::machine {
    namespace Machine {
        auto logicalProcessorCount() -> u32 {
            #ifdef _WIN32
                DWORD_PTR processMask = 0;
                DWORD_PTR systemMask = 0;
                const BOOL result = GetProcessAffinityMask(GetCurrentProcess(), &processMask, &systemMask);
                MACRO_ENFORCE(result != 0);

                u32 count = 0;
                for (u32 index = 0; index < ((u32) (sizeof(DWORD_PTR) * 8)); index += 1) {
                    if ((processMask & (((DWORD_PTR) 1) << index)) != 0) {
                        count += 1;
                    }
                }

                MACRO_ENFORCE(count > 0);

                return count;
            #elif defined(__wasm__)
                return 1;
            #elif defined(__linux__)
                cpu_set_t set;
                CPU_ZERO(&set);
                const int result = sched_getaffinity(0, sizeof(set), &set);
                MACRO_ENFORCE(result == 0);

                u32 count = 0;
                for (u32 index = 0; ((long) index) < ((long) CPU_SETSIZE); index += 1) {
                    if (CPU_ISSET((int) index, &set)) {
                        count += 1;
                    }
                }

                MACRO_ENFORCE(count > 0);

                return count;
            #else
                const long count = sysconf(_SC_NPROCESSORS_ONLN);
                MACRO_ENFORCE(count > 0);

                return (u32) count;
            #endif
        }
    }
}