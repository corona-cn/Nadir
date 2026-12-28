#pragma once
#include <assert.h>
#include <stdlib.h>

//
// MACRO_FORCE_INLINE（强制内联宏）
// 仅用于函数声明与定义，强制将函数内联至调用处展开
//
#if defined(_MSC_VER)
    #define MACRO_FORCE_INLINE \
        __forceinline
#elif defined(__GNUC__) || defined(__clang__)
    #define MACRO_FORCE_INLINE \
        inline __attribute__((always_inline))
#else
    #define MACRO_FORCE_INLINE \
        inline
#endif


//
// MACRO_ENFORCE（强制条件宏）
// 仅用于执行流上，输入的表达式条件不成立时 DEBUG 停下、RELEASE 终止进程
//
#if defined(NDEBUG)
    #define MACRO_ENFORCE(expression) \
        ((expression) ? ((void) 0) : (abort(), (void) 0))
#else
    #define MACRO_ENFORCE(expression) \
        ((expression) ? ((void) 0) : (assert(expression), abort(), (void) 0))
#endif