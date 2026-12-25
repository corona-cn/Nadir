option casemap:none
.code

public Extern_ExecutionContext_transfer
    Extern_ExecutionContext_transfer proc
        ; 保存当前执行上下文的浮点/向量寄存器状态
        movdqa xmmword ptr [rcx + 000h], xmm6
        movdqa xmmword ptr [rcx + 010h], xmm7
        movdqa xmmword ptr [rcx + 020h], xmm8
        movdqa xmmword ptr [rcx + 030h], xmm9
        movdqa xmmword ptr [rcx + 040h], xmm10
        movdqa xmmword ptr [rcx + 050h], xmm11
        movdqa xmmword ptr [rcx + 060h], xmm12
        movdqa xmmword ptr [rcx + 070h], xmm13
        movdqa xmmword ptr [rcx + 080h], xmm14
        movdqa xmmword ptr [rcx + 090h], xmm15

        ; 保存当前执行上下文的通用寄存器状态
        mov qword ptr [rcx + 0A8h], rbx
        mov qword ptr [rcx + 0B0h], rbp
        mov qword ptr [rcx + 0B8h], rdi
        mov qword ptr [rcx + 0C0h], rsi
        mov qword ptr [rcx + 0C8h], r12
        mov qword ptr [rcx + 0D0h], r13
        mov qword ptr [rcx + 0D8h], r14
        mov qword ptr [rcx + 0E0h], r15

        ; 保存当前执行流的栈位置
        mov qword ptr [rcx + 0A0h], rsp

        ; 保存当前执行上下文所属线程的栈范围
        mov rax, gs:[8]
        mov qword ptr [rcx + 0E8h], rax
        mov rax, gs:[10h]
        mov qword ptr [rcx + 0F0h], rax

        ; 将目标执行上下文的浮点/向量寄存器状态加载到当前执行上下文
        movdqa xmm6, xmmword ptr [rdx + 000h]
        movdqa xmm7, xmmword ptr [rdx + 010h]
        movdqa xmm8, xmmword ptr [rdx + 020h]
        movdqa xmm9, xmmword ptr [rdx + 030h]
        movdqa xmm10, xmmword ptr [rdx + 040h]
        movdqa xmm11, xmmword ptr [rdx + 050h]
        movdqa xmm12, xmmword ptr [rdx + 060h]
        movdqa xmm13, xmmword ptr [rdx + 070h]
        movdqa xmm14, xmmword ptr [rdx + 080h]
        movdqa xmm15, xmmword ptr [rdx + 090h]

        ; 将目标执行上下文的通用寄存器状态加载到当前执行上下文
        mov rbx, qword ptr [rdx + 0A8h]
        mov rbp, qword ptr [rdx + 0B0h]
        mov rdi, qword ptr [rdx + 0B8h]
        mov rsi, qword ptr [rdx + 0C0h]
        mov r12, qword ptr [rdx + 0C8h]
        mov r13, qword ptr [rdx + 0D0h]
        mov r14, qword ptr [rdx + 0D8h]
        mov r15, qword ptr [rdx + 0E0h]

        ; 将目标执行上下文所属线程的栈范围加载到当前执行上下文
        mov rax, qword ptr [rdx + 0E8h]
        mov gs:[8], rax
        mov rax, qword ptr [rdx + 0F0h]
        mov gs:[10h], rax

        ; 将目标执行流的栈位置加载到当前执行流
        mov rsp, qword ptr [rdx + 0A0h]

        ; 完成到目标执行流的跳转
        ret
    Extern_ExecutionContext_transfer endp

end