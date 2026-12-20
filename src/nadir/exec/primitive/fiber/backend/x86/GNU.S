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
    movl %ebx, 4(%eax)
    movl %esi, 8(%eax)
    movl %edi, 12(%eax)
    movl %ebp, 16(%eax)

    // 保存当前执行流的栈位置
    movl %esp, 0(%eax)

    // 将目标执行上下文的通用寄存器状态加载到当前执行上下文
    movl 4(%edx), %ebx
    movl 8(%edx), %esi
    movl 12(%edx), %edi
    movl 16(%edx), %ebp

    // 将目标执行流的栈位置加载到当前执行流
    movl 0(%edx), %esp

    // 完成到目标执行流的跳转
    ret

    #if !defined(__APPLE__)
        .size Extern_ExecutionContext_transfer, .-Extern_ExecutionContext_transfer
    #endif

#if !defined(__APPLE__)
    .section .note.GNU-stack,"",@progbits
#endif