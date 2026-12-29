#include <windows.h>

#include "../common/CommonLogger.hpp"

namespace Nadir::test::sync::primitive { auto Screener_test() -> void; }
namespace Nadir::test::sync::primitive { auto Permit_test() -> void; }
namespace Nadir::test::sync::primitive { auto Muster_test() -> void; }
namespace Nadir::test::sync::primitive { auto MemoryFence_test() -> void; }
namespace Nadir::test::sync::primitive { auto Atomic_test() -> void; }

namespace Nadir::test::sync::primitive::lock { auto SpinLock_test() -> void; }
namespace Nadir::test::sync::primitive::lock { auto BlockingLock_test() -> void; }
namespace Nadir::test::sync::primitive::lock { auto ReadWriteLock_test() -> void; }

namespace Nadir::test::sync::pattern::blip { auto Blip_test() -> void; }
namespace Nadir::test::sync::pattern::latch { auto Latch_test() -> void; }
namespace Nadir::test::sync::pattern::once { auto OnceCell_test() -> void; }

namespace Nadir::test::exec::primitive::thread { auto Thread_test() -> void; }
namespace Nadir::test::exec::primitive::thread { auto CurrentThread_test() -> void; }

namespace Nadir::test::exec::primitive::machine { auto Machine_test() -> void; }

namespace Nadir::test::chrono::primitive { auto Duration_test() -> void; }
namespace Nadir::test::chrono::primitive { auto MonotonicInstant_test() -> void; }
namespace Nadir::test::chrono::primitive { auto RealtimeInstant_test() -> void; }

namespace Nadir::test::chrono::primitive::clock { auto MonotonicClock_test() -> void; }
namespace Nadir::test::chrono::primitive::clock { auto RealtimeClock_test() -> void; }

namespace Nadir::test::number::primitive::multiprecision { auto BigInt_test() -> void; }

namespace Nadir::test::exec::primitive::context { auto ExecutionContext_test() -> void; }

namespace Nadir::test::exec::primitive::fiber { auto Fiber_test() -> void; }

namespace Nadir::test::bit::primitive { auto BitScan_test() -> void; }


int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    CommonLogger::setRoot(PROJECT_SOURCE_DIR);



    return 0;
}