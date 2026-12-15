# === 配置 CMake === #
cmake_minimum_required(VERSION 3.21)


# === 配置项目 === #
# 项目定义 #
project(Nadir LANGUAGES C CXX)

# MSVC 编码 #
if(MSVC)
	add_compile_options(/utf-8)
endif()


# === 配置语言标准 === #
# C #
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++ #
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# === 配置构建目标 === #
# 项目目标 #
add_library(Nadir STATIC
	src/nadir/sync/primitive/Atomic.hpp
	src/nadir/sync/primitive/Atomic.cpp
	include/nadir/sync/primitive/Atomic.hpp
	src/nadir/sync/pattern/once/OnceCell.hpp
	src/nadir/sync/pattern/once/OnceCell.cpp
	include/nadir/sync/pattern/once/OnceCell.hpp
	src/nadir/chrono/primitive/clock/MonotonicClock.hpp
	src/nadir/chrono/primitive/clock/MonotonicClock.cpp
	include/nadir/chrono/primitive/clock/MonotonicClock.hpp
	src/nadir/exec/primitive/thread/Thread.hpp
	src/nadir/exec/primitive/thread/Thread.cpp
	include/nadir/exec/primitive/thread/Thread.hpp
	src/nadir/exec/primitive/thread/CurrentThread.hpp
	src/nadir/exec/primitive/thread/CurrentThread.cpp
	include/nadir/exec/primitive/thread/CurrentThread.hpp
	src/nadir/sync/primitive/Screener.hpp
	src/nadir/sync/primitive/Screener.cpp
	include/nadir/sync/primitive/Screener.hpp
	src/nadir/sync/pattern/blip/Blip.hpp
	src/nadir/sync/pattern/blip/Blip.cpp
	include/nadir/sync/pattern/blip/Blip.hpp
	src/nadir/sync/primitive/lock/SpinLock.hpp
	src/nadir/sync/primitive/lock/SpinLock.cpp
	include/nadir/sync/primitive/lock/SpinLock.hpp
	src/nadir/sync/primitive/lock/BlockingLock.hpp
	src/nadir/sync/primitive/lock/BlockingLock.cpp
	include/nadir/sync/primitive/lock/BlockingLock.hpp
	src/nadir/sync/primitive/lock/ReadWriteLock.hpp
	src/nadir/sync/primitive/lock/ReadWriteLock.cpp
	include/nadir/sync/primitive/lock/ReadWriteLock.hpp
	src/nadir/chrono/primitive/clock/RealtimeClock.hpp
	src/nadir/chrono/primitive/clock/RealtimeClock.cpp
	include/nadir/chrono/primitive/clock/RealtimeClock.hpp
	src/nadir/sync/primitive/MemoryFence.hpp
	src/nadir/sync/primitive/MemoryFence.cpp
	include/nadir/sync/primitive/MemoryFence.hpp
	src/nadir/sync/primitive/Muster.hpp
	src/nadir/sync/primitive/Muster.cpp
	include/nadir/sync/primitive/Muster.hpp
	src/nadir/chrono/primitive/Duration.hpp
	src/nadir/chrono/primitive/Duration.cpp
	include/nadir/chrono/primitive/Duration.hpp
	src/nadir/chrono/primitive/MonotonicInstant.hpp
	src/nadir/chrono/primitive/MonotonicInstant.cpp
	include/nadir/chrono/primitive/MonotonicInstant.hpp
	src/nadir/chrono/primitive/RealtimeInstant.hpp
	src/nadir/chrono/primitive/RealtimeInstant.cpp
	include/nadir/chrono/primitive/RealtimeInstant.hpp
	src/nadir/sync/primitive/Permit.hpp
	src/nadir/sync/primitive/Permit.cpp
	include/nadir/sync/primitive/Permit.hpp
	src/nadir/sync/pattern/latch/Latch.hpp
	src/nadir/sync/pattern/latch/Latch.cpp
	include/nadir/sync/pattern/latch/Latch.hpp
	src/nadir/exec/primitive/machine/Machine.hpp
	src/nadir/exec/primitive/machine/Machine.cpp
	include/nadir/exec/primitive/machine/Machine.hpp
	src/nadir/number/primitive/multiprecision/BigInt.hpp
	src/nadir/number/primitive/multiprecision/BigInt.cpp
	include/nadir/number/primitive/multiprecision/BigInt.hpp
)
target_include_directories(Nadir PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
	${CMAKE_CURRENT_SOURCE_DIR}/common
)
target_compile_features(Nadir PUBLIC cxx_std_${CMAKE_CXX_STANDARD})

# 项目测试目标 #
if(PROJECT_IS_TOP_LEVEL)
	add_executable(NadirTest
		test/Test.cpp
		common/CommonLogger.hpp
		include/nadir/sync/primitive/Atomic.hpp
		include/nadir/sync/pattern/once/OnceCell.hpp
		include/nadir/chrono/primitive/clock/MonotonicClock.hpp
		include/nadir/exec/primitive/thread/Thread.hpp
		include/nadir/exec/primitive/thread/CurrentThread.hpp
		include/nadir/sync/primitive/Screener.hpp
		include/nadir/sync/pattern/blip/Blip.hpp
		include/nadir/sync/primitive/lock/SpinLock.hpp
		include/nadir/sync/primitive/lock/BlockingLock.hpp
		include/nadir/sync/primitive/lock/ReadWriteLock.hpp
		include/nadir/chrono/primitive/clock/RealtimeClock.hpp
		include/nadir/sync/primitive/MemoryFence.hpp
		include/nadir/sync/primitive/Muster.hpp
		include/nadir/chrono/primitive/Duration.hpp
		include/nadir/chrono/primitive/MonotonicInstant.hpp
		include/nadir/chrono/primitive/RealtimeInstant.hpp
		include/nadir/sync/primitive/Permit.hpp
		include/nadir/sync/pattern/latch/Latch.hpp
		include/nadir/exec/primitive/machine/Machine.hpp
		test/nadir/sync/primitive/Screener.cpp
		test/nadir/sync/primitive/Permit.cpp
		test/nadir/sync/primitive/Muster.cpp
		test/nadir/sync/primitive/MemoryFence.cpp
		test/nadir/sync/primitive/Atomic.cpp
		test/nadir/sync/primitive/lock/SpinLock.cpp
		test/nadir/sync/primitive/lock/BlockingLock.cpp
		test/nadir/sync/primitive/lock/ReadWriteLock.cpp
		test/nadir/sync/pattern/blip/Blip.cpp
		test/nadir/sync/pattern/latch/Latch.cpp
		test/nadir/sync/pattern/once/OnceCell.cpp
		test/nadir/exec/primitive/thread/Thread.cpp
		test/nadir/exec/primitive/thread/CurrentThread.cpp
		test/nadir/chrono/primitive/Duration.cpp
		test/nadir/chrono/primitive/MonotonicInstant.cpp
		test/nadir/chrono/primitive/RealtimeInstant.cpp
		test/nadir/chrono/primitive/clock/MonotonicClock.cpp
		test/nadir/chrono/primitive/clock/RealtimeClock.cpp
		test/nadir/exec/primitive/machine/Machine.cpp
		include/nadir/number/primitive/multiprecision/BigInt.hpp
		test/nadir/number/primitive/multiprecision/BigInt.cpp
	)
endif()

# 项目基准目标 #
if(PROJECT_IS_TOP_LEVEL)
	add_executable(NadirBench
		bench/Bench.cpp
		common/CommonLogger.hpp
		include/nadir/sync/primitive/Atomic.hpp
		include/nadir/sync/pattern/once/OnceCell.hpp
		include/nadir/chrono/primitive/clock/MonotonicClock.hpp
		include/nadir/exec/primitive/thread/Thread.hpp
		include/nadir/exec/primitive/thread/CurrentThread.hpp
		include/nadir/sync/primitive/Screener.hpp
		include/nadir/sync/pattern/blip/Blip.hpp
		include/nadir/sync/primitive/lock/SpinLock.hpp
		include/nadir/sync/primitive/lock/BlockingLock.hpp
		include/nadir/sync/primitive/lock/ReadWriteLock.hpp
		include/nadir/chrono/primitive/clock/RealtimeClock.hpp
		include/nadir/sync/primitive/MemoryFence.hpp
		include/nadir/sync/primitive/Muster.hpp
		include/nadir/chrono/primitive/Duration.hpp
		include/nadir/chrono/primitive/MonotonicInstant.hpp
		include/nadir/chrono/primitive/RealtimeInstant.hpp
		include/nadir/sync/primitive/Permit.hpp
		include/nadir/sync/pattern/latch/Latch.hpp
		include/nadir/exec/primitive/machine/Machine.hpp
		include/nadir/number/primitive/multiprecision/BigInt.hpp
	)
endif()


# === 配置编译选项 === #
# MSVC #
if(MSVC)
	# 通用配置 #
	target_compile_options(Nadir PRIVATE /permissive- /Zc:__cplusplus)
	target_compile_options(Nadir PRIVATE $<$<CONFIG:Release>:/O2>)

	# 顶层配置 #
	if(PROJECT_IS_TOP_LEVEL)
		# 项目测试目标
		target_compile_options(NadirTest PRIVATE /permissive- /Zc:__cplusplus)
		target_compile_options(NadirTest PRIVATE $<$<CONFIG:Release>:/O2>)
		target_link_options(NadirTest PRIVATE $<$<CONFIG:Release>:/OPT:REF /OPT:ICF>)

		# 项目基准目标
		target_compile_options(NadirBench PRIVATE /permissive- /Zc:__cplusplus)
		target_compile_options(NadirBench PRIVATE $<$<CONFIG:Release>:/O2>)
		target_link_options(NadirBench PRIVATE $<$<CONFIG:Release>:/OPT:REF /OPT:ICF>)
	endif()
endif()

# LTO #
include(CheckIPOSupported)
check_ipo_supported(RESULT IPO_SUPPORTED OUTPUT IPO_ERROR)
if(IPO_SUPPORTED)
	# 通用配置 #
	set_target_properties(Nadir PROPERTIES INTERPROCEDURAL_OPTIMIZATION $<CONFIG:Release>)

	# 顶层配置 #
	if(PROJECT_IS_TOP_LEVEL)
		# 项目测试目标
		set_target_properties(NadirTest PROPERTIES INTERPROCEDURAL_OPTIMIZATION $<CONFIG:Release>)

		# 项目基准目标
		set_target_properties(NadirBench PROPERTIES INTERPROCEDURAL_OPTIMIZATION $<CONFIG:Release>)
	endif()
else()
	message(WARNING "IPO/LTO not supported: ${IPO_ERROR}")
endif()


# === 配置第三方库 === #
if(PROJECT_IS_TOP_LEVEL)
	include(FetchContent)

	# nanobench #
	FetchContent_Declare(
		nanobench
		GIT_REPOSITORY https://github.com/martinus/nanobench.git
		GIT_TAG v4.3.11
		GIT_SHALLOW TRUE
	)
	FetchContent_MakeAvailable(nanobench)
endif()


# === 配置链接库 === #
# 通用配置 #
if(WIN32)
	target_link_libraries(Nadir PRIVATE
		# 同步原语
		Synchronization
	)
else()
	find_package(Threads REQUIRED)
	target_link_libraries(Nadir PRIVATE
		# 线程库
		Threads::Threads
	)
endif()

# 顶层配置 #
if(PROJECT_IS_TOP_LEVEL)
	# 内部库 #
	target_link_libraries(NadirTest PRIVATE
		Nadir
	)

	target_link_libraries(NadirBench PRIVATE
		Nadir
	)

	# 外部库 #
	target_link_libraries(NadirBench PRIVATE
		nanobench
	)
endif()


# === 配置宏定义 === #
# 项目目标 #
target_compile_definitions(Nadir PRIVATE
	# 编译器宏
	_CRT_SECURE_NO_WARNINGS
)

# 项目测试目标 #
if(PROJECT_IS_TOP_LEVEL)
	target_compile_definitions(NadirTest PRIVATE
		# 编译器宏
		_CRT_SECURE_NO_WARNINGS

		# 源路径宏
		PROJECT_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
	)
endif()

# 项目基准目标 #
if(PROJECT_IS_TOP_LEVEL)
	target_compile_definitions(NadirBench PRIVATE
		# 编译器宏
		_CRT_SECURE_NO_WARNINGS

		# 源路径宏
		PROJECT_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
	)
endif()