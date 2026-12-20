.text

#if defined(__APPLE__)
    .globl _Extern_ExecutionContext_transfer
    _Extern_ExecutionContext_transfer:
#else
    .globl Extern_ExecutionContext_transfer
    .type Extern_ExecutionContext_transfer, @function
    Extern_ExecutionContext_transfer:
#endif
    // 保存当前执行上下文的通用寄存器状态
    movq %rbx, 8(%rdi)
    movq %rbp, 16(%rdi)
    movq %r12, 24(%rdi)
    movq %r13, 32(%rdi)
    movq %r14, 40(%rdi)
    movq %r15, 48(%rdi)

    // 保存当前执行流的栈位置
    movq %rsp, 0(%rdi)

    // 将目标执行上下文的通用寄存器状态加载到当前执行上下文
    movq 8(%rsi), %rbx
    movq 16(%rsi), %rbp
    movq 24(%rsi), %r12
    movq 32(%rsi), %r13
    movq 40(%rsi), %r14
    movq 48(%rsi), %r15

    // 将目标执行流的栈位置加载到当前执行流
    movq 0(%rsi), %rsp

    // 完成到目标执行流的跳转
    ret

    #if !defined(__APPLE__)
        .size Extern_ExecutionContext_transfer, .-Extern_ExecutionContext_transfer
    #endif

#if !defined(__APPLE__)
    .section .note.GNU-stack,"",@progbits
#endif