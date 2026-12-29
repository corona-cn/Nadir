#include "../../../../../include/nadir/exec/primitive/machine/Machine.hpp"
#include "../../../../../common/CommonLogger.hpp"

#include <stdlib.h>

namespace Nadir::test::exec::primitive::machine {
    namespace {
        namespace Internal {
            auto testLogicalProcessorCount() -> void {
                LOGGER_INDENT_BLOCK("logicalProcessorCount") {
                    LOGGER_INDENT_BLOCK("返回至少一个处理器") {
                        const u32 count = include::exec::primitive::machine::Machine::logicalProcessorCount();

                        LOGGER_LOG("逻辑处理器数 = %u", count);

                        if (count < 1) {
                            LOGGER_LOG("❌ 逻辑处理器数为 %u", count);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }

                    LOGGER_INDENT_BLOCK("多次调用返回值相同") {
                        const u32 first = include::exec::primitive::machine::Machine::logicalProcessorCount();
                        const u32 second = include::exec::primitive::machine::Machine::logicalProcessorCount();

                        LOGGER_LOG("两次返回 %u 与 %u", first, second);

                        if (first != second) {
                            LOGGER_LOG("❌ 两次返回不同值：%u 与 %u", first, second);
                            abort();
                        }
                        LOGGER_LOG("✔ 已通过");
                    }
                }
            }
        }
    }


    namespace Machine {
        auto test() -> void {
            LOGGER_INDENT_BLOCK("Machine 测试") {
                Internal::testLogicalProcessorCount();
            }
        }
    }
}