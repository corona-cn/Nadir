# === 配置 CMake === #
cmake_minimum_required(VERSION 3.26)


# === 配置项目 === #
# 项目定义 #
project(Nadir LANGUAGES C CXX)

# MSVC 编码 #
if(MSVC)
	add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:/utf-8>)
endif()


# === 配置汇编语言 === #
if(MSVC)
	if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64" OR CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
		enable_language(ASM_MASM)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64" OR CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARMV")
		enable_language(ASM_MARMASM)
	else()
		message(FATAL_ERROR "Unsupported MSVC architecture '${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}'.")
	endif()
elseif(NOT CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
	enable_language(ASM)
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
	common/CommonPrimitive.hpp
	common/CommonMacro.hpp
	common/CommonLogger.hpp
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
	include/nadir/exec/primitive/context/ExecutionContext.hpp
	src/nadir/bit/primitive/BitScan.hpp
	src/nadir/bit/primitive/BitScan.cpp
	include/nadir/bit/primitive/BitScan.hpp
)
target_include_directories(Nadir PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
	${CMAKE_CURRENT_SOURCE_DIR}/common
)
target_compile_features(Nadir PUBLIC cxx_std_${CMAKE_CXX_STANDARD})

# 项目目标平台 #
if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
elseif(MSVC)
	if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
		# Windows x64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
		# Windows x86
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64")
		# Windows ARM64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARMV")
		# Windows ARM32
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	else()
		message(FATAL_ERROR "Unsupported MSVC architecture '${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}'.")
	endif()
else()
	if(CMAKE_OSX_ARCHITECTURES MATCHES "^(x86_64|amd64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$"))
		# Linux / macOS / Android / BSD x86_64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(i[3-6]86|x86)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(i[3-6]86|x86)$"))
		# Linux / macOS / Android / BSD x86
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(aarch64|arm64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$"))
		# Linux / macOS / Android / BSD ARM64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(arm|armv[0-9].*)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm|armv[0-9].*)$"))
		# Linux / macOS / Android / BSD ARM32
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/ExecutionContext.hpp
			src/nadir/exec/primitive/fiber/Fiber.hpp
			src/nadir/exec/primitive/fiber/Fiber.cpp
			include/nadir/exec/primitive/fiber/Fiber.hpp
		)
	else()
		message(FATAL_ERROR "Unsupported architecture '${CMAKE_SYSTEM_PROCESSOR}'.")
	endif()
endif()

# 项目目标汇编 #
if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
elseif(MSVC)
	if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
		# Windows x64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/x86_64/MSVC.asm
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
		# Windows x86
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/x86/MSVC.asm
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64")
		# Windows ARM64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/arm64/MSVC.asm
		)
	elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARMV")
		# Windows ARM32
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/arm32/MSVC.asm
		)
	else()
		message(FATAL_ERROR "Unsupported MSVC architecture '${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}'.")
	endif()
else()
	if(CMAKE_OSX_ARCHITECTURES MATCHES "^(x86_64|amd64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$"))
		# Linux / macOS / Android / BSD x86_64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/x86_64/GNU.S
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(i[3-6]86|x86)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(i[3-6]86|x86)$"))
		# Linux / macOS / Android / BSD x86
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/x86/GNU.S
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(aarch64|arm64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$"))
		# Linux / macOS / Android / BSD ARM64
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/arm64/GNU.S
		)
	elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(arm|armv[0-9].*)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm|armv[0-9].*)$"))
		# Linux / macOS / Android / BSD ARM32
		target_sources(Nadir PRIVATE
			src/nadir/exec/primitive/context/backend/arm32/GNU.S
		)
	else()
		message(FATAL_ERROR "Unsupported architecture '${CMAKE_SYSTEM_PROCESSOR}'.")
	endif()
endif()

# 项目测试目标 #
if(PROJECT_IS_TOP_LEVEL)
	# 项目测试目标源 #
	add_executable(NadirTest
		test/Test.cpp
		common/CommonPrimitive.hpp
		common/CommonMacro.hpp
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
		include/nadir/exec/primitive/context/ExecutionContext.hpp
		test/nadir/exec/primitive/context/ExecutionContext.cpp
		include/nadir/bit/primitive/BitScan.hpp
	)

	# 项目测试目标平台 #
	if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
	elseif(MSVC)
		if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
			# Windows x64
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
			# Windows x86
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64")
			# Windows ARM64
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARMV")
			# Windows ARM32
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		else()
			message(FATAL_ERROR "Unsupported MSVC architecture '${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}'.")
		endif()
	else()
		if(CMAKE_OSX_ARCHITECTURES MATCHES "^(x86_64|amd64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$"))
			# Linux / macOS / Android / BSD x86_64
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(i[3-6]86|x86)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(i[3-6]86|x86)$"))
			# Linux / macOS / Android / BSD x86
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(aarch64|arm64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$"))
			# Linux / macOS / Android / BSD ARM64
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(arm|armv[0-9].*)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm|armv[0-9].*)$"))
			# Linux / macOS / Android / BSD ARM32
			target_sources(NadirTest PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
				test/nadir/exec/primitive/fiber/Fiber.cpp
			)
		else()
			message(FATAL_ERROR "Unsupported architecture '${CMAKE_SYSTEM_PROCESSOR}'.")
		endif()
	endif()
endif()

# 项目基准目标 #
if(PROJECT_IS_TOP_LEVEL)
	# 项目基准目标源 #
	add_executable(NadirBench
		bench/Bench.cpp
		common/CommonPrimitive.hpp
		common/CommonMacro.hpp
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
		include/nadir/exec/primitive/context/ExecutionContext.hpp
		include/nadir/bit/primitive/BitScan.hpp
		test/nadir/bit/primitive/BitScan.cpp
	)

	# 项目基准目标平台 #
	if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
	elseif(MSVC)
		if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
			# Windows x64
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "X86")
			# Windows x86
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "ARM64")
			# Windows ARM64
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^ARMV")
			# Windows ARM32
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		else()
			message(FATAL_ERROR "Unsupported MSVC architecture '${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}'.")
		endif()
	else()
		if(CMAKE_OSX_ARCHITECTURES MATCHES "^(x86_64|amd64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64)$"))
			# Linux / macOS / Android / BSD x86_64
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(i[3-6]86|x86)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(i[3-6]86|x86)$"))
			# Linux / macOS / Android / BSD x86
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(aarch64|arm64)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$"))
			# Linux / macOS / Android / BSD ARM64
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		elseif(CMAKE_OSX_ARCHITECTURES MATCHES "^(arm|armv[0-9].*)$" OR (NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm|armv[0-9].*)$"))
			# Linux / macOS / Android / BSD ARM32
			target_sources(NadirBench PRIVATE
				include/nadir/exec/primitive/fiber/Fiber.hpp
			)
		else()
			message(FATAL_ERROR "Unsupported architecture '${CMAKE_SYSTEM_PROCESSOR}'.")
		endif()
	endif()
endif()


# === 配置编译选项 === #
# MSVC #
if(MSVC)
	# 通用配置 #
	target_compile_options(Nadir PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/permissive- /Zc:__cplusplus>)
	target_compile_options(Nadir PRIVATE $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C,CXX>>:/O2>)

	# 顶层配置 #
	if(PROJECT_IS_TOP_LEVEL)
		# 项目测试目标
		target_compile_options(NadirTest PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/permissive- /Zc:__cplusplus>)
		target_compile_options(NadirTest PRIVATE $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C,CXX>>:/O2>)
		target_link_options(NadirTest PRIVATE $<$<CONFIG:Release>:/OPT:REF /OPT:ICF>)

		# 项目基准目标
		target_compile_options(NadirBench PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/permissive- /Zc:__cplusplus>)
		target_compile_options(NadirBench PRIVATE $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:C,CXX>>:/O2>)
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