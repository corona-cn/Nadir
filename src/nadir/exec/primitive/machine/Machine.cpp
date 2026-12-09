#include "Machine.hpp"

#include <assert.h>
#include <stdlib.h>

#ifdef _WIN32
    #define _WIN32_WINNT 0x0602
    #include <windows.h>
#else
    #include <sched.h>
    #include <unistd.h>
#endif

namespace Nadir::src::exec::primitive::machine {
    auto Machine_logicalProcessorCount() -> u32 {
        #ifdef _WIN32
            return (u32) GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
        #elif defined(__wasm__)
            return 1;
        #elif defined(__linux__)
            cpu_set_t set;
            CPU_ZERO(&set);
            if (sched_getaffinity(0, sizeof(set), &set) != 0) {
                assert(false);
                abort();
            }

            u32 count = 0;
            for (u32 index = 0; (long) index < (long) CPU_SETSIZE; index += 1) {
                if (CPU_ISSET((int) index, &set)) {
                    count += 1;
                }
            }

            return count;
        #else
            const long count = sysconf(_SC_NPROCESSORS_ONLN);
            if (count <= 0) {
                assert(false);
                abort();
            }

            return (u32) count;
        #endif
    }
}