#ifdef _WIN32
    #include <windows.h>

    #ifdef MemoryFence
        #undef MemoryFence
    #endif
#endif

#include "../common/CommonLogger.hpp"

namespace Nadir::test::sync::primitive::Screener { auto test() -> void; }
namespace Nadir::test::sync::primitive::Permit { auto test() -> void; }
namespace Nadir::test::sync::primitive::Muster { auto test() -> void; }
namespace Nadir::test::sync::primitive::MemoryFence { auto test() -> void; }
namespace Nadir::test::sync::primitive::Atomic { auto test() -> void; }

namespace Nadir::test::sync::primitive::lock::SpinLock { auto test() -> void; }
namespace Nadir::test::sync::primitive::lock::BlockingLock { auto test() -> void; }
namespace Nadir::test::sync::primitive::lock::ReadWriteLock { auto test() -> void; }

namespace Nadir::test::sync::pattern::blip::Blip { auto test() -> void; }
namespace Nadir::test::sync::pattern::latch::Latch { auto test() -> void; }
namespace Nadir::test::sync::pattern::once::OnceCell { auto test() -> void; }

namespace Nadir::test::exec::primitive::thread::Thread { auto test() -> void; }
namespace Nadir::test::exec::primitive::thread::CurrentThread { auto test() -> void; }

namespace Nadir::test::exec::primitive::machine::Machine { auto test() -> void; }

namespace Nadir::test::chrono::primitive::Duration { auto test() -> void; }
namespace Nadir::test::chrono::primitive::MonotonicInstant { auto test() -> void; }
namespace Nadir::test::chrono::primitive::RealtimeInstant { auto test() -> void; }

namespace Nadir::test::chrono::primitive::clock::MonotonicClock { auto test() -> void; }
namespace Nadir::test::chrono::primitive::clock::RealtimeClock { auto test() -> void; }

namespace Nadir::test::number::primitive::multiprecision::BigInt { auto test() -> void; }

namespace Nadir::test::exec::primitive::context::ExecutionContext { auto test() -> void; }

namespace Nadir::test::exec::primitive::fiber::Fiber { auto test() -> void; }

namespace Nadir::test::bit::primitive::BitScan { auto test() -> void; }


int main(void) {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
    #endif

    CommonLogger::setRoot(PROJECT_SOURCE_DIR);



    return 0;
}