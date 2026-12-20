option casemap:none
.code

public Extern_ExecutionContext_transfer
    Extern_ExecutionContext_transfer proc
        ; 保存当前执行上下文的浮点/向量寄存器状态
        str d8, [x0, 000h]
        str d9, [x0, 008h]
        str d10, [x0, 010h]
        str d11, [x0, 018h]
        str d12, [x0, 020h]
        str d13, [x0, 028h]
        str d14, [x0, 030h]
        str d15, [x0, 038h]

        ; 保存当前执行上下文的通用寄存器状态
        str x19, [x0, 040h]
        str x20, [x0, 048h]
        str x21, [x0, 050h]
        str x22, [x0, 058h]
        str x23, [x0, 060h]
        str x24, [x0, 068h]
        str x25, [x0, 070h]
        str x26, [x0, 078h]
        str x27, [x0, 080h]
        str x28, [x0, 088h]
        str x29, [x0, 090h]
        str x30, [x0, 098h]

        ; 保存当前执行流的栈位置
        mov x9, sp
        str x9, [x0, 0A0h]
        str x30, [x0, 0A8h]

        ; 保存当前执行上下文所属线程的栈范围
        ldr x9, [x18, 008h]
        str x9, [x0, 0B0h]
        ldr x9, [x18, 010h]
        str x9, [x0, 0B8h]

        ; 将目标执行上下文的浮点/向量寄存器状态加载到当前执行上下文
        ldr d8, [x1, 000h]
        ldr d9, [x1, 008h]
        ldr d10, [x1, 010h]
        ldr d11, [x1, 018h]
        ldr d12, [x1, 020h]
        ldr d13, [x1, 028h]
        ldr d14, [x1, 030h]
        ldr d15, [x1, 038h]

        ; 将目标执行上下文的通用寄存器状态加载到当前执行上下文
        ldr x19, [x1, 040h]
        ldr x20, [x1, 048h]
        ldr x21, [x1, 050h]
        ldr x22, [x1, 058h]
        ldr x23, [x1, 060h]
        ldr x24, [x1, 068h]
        ldr x25, [x1, 070h]
        ldr x26, [x1, 078h]
        ldr x27, [x1, 080h]
        ldr x28, [x1, 088h]
        ldr x29, [x1, 090h]
        ldr x30, [x1, 098h]

        ; 将目标执行上下文所属线程的栈范围加载到当前执行上下文
        ldr x9, [x1, 0B0h]
        str x9, [x18, 008h]
        ldr x9, [x1, 0B8h]
        str x9, [x18, 010h]

        ; 将目标执行流的栈位置加载到当前执行流
        ldr x9, [x1, 0A0h]
        mov sp, x9
        ldr x16, [x1, 0A8h]

        ; 完成到目标执行流的跳转
        br x16
    Extern_ExecutionContext_transfer endp

end