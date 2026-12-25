option casemap:none
.code

public Extern_ExecutionContext_transfer
    Extern_ExecutionContext_transfer proc
        ; 保存当前执行上下文的浮点/向量寄存器状态
        vstr d8, [r0, #000]
        vstr d9, [r0, #008]
        vstr d10, [r0, #016]
        vstr d11, [r0, #024]
        vstr d12, [r0, #032]
        vstr d13, [r0, #040]
        vstr d14, [r0, #048]
        vstr d15, [r0, #056]

        ; 保存当前执行上下文的通用寄存器状态
        str r4, [r0, #040]
        str r5, [r0, #044]
        str r6, [r0, #048]
        str r7, [r0, #04C]
        str r8, [r0, #050]
        str r9, [r0, #054]
        str r10, [r0, #058]
        str r11, [r0, #05C]

        ; 保存当前执行流的栈位置
        str sp, [r0, #060]
        str lr, [r0, #064]
        str lr, [r0, #068]

        ; 保存当前执行上下文所属线程的栈范围
        mrc p15, 0, r2, c13, c0, 2
        ldr r3, [r2, #004]
        str r3, [r0, #06C]
        ldr r3, [r2, #008]
        str r3, [r0, #070]

        ; 将目标执行上下文的浮点/向量寄存器状态加载到当前执行上下文
        vldr d8, [r1, #000]
        vldr d9, [r1, #008]
        vldr d10, [r1, #016]
        vldr d11, [r1, #024]
        vldr d12, [r1, #032]
        vldr d13, [r1, #040]
        vldr d14, [r1, #048]
        vldr d15, [r1, #056]

        ; 将目标执行上下文的通用寄存器状态加载到当前执行上下文
        ldr r4, [r1, #040]
        ldr r5, [r1, #044]
        ldr r6, [r1, #048]
        ldr r7, [r1, #04C]
        ldr r8, [r1, #050]
        ldr r9, [r1, #054]
        ldr r10, [r1, #058]
        ldr r11, [r1, #05C]

        ; 将目标执行上下文所属线程的栈范围加载到当前执行上下文
        mrc p15, 0, r2, c13, c0, 2
        ldr r3, [r1, #06C]
        str r3, [r2, #004]
        ldr r3, [r1, #070]
        str r3, [r2, #008]

        ; 将目标执行流的栈位置加载到当前执行流
        ldr r12, [r1, #060]
        mov sp, r12
        ldr r12, [r1, #064]
        mov lr, r12
        ldr r12, [r1, #068]

        ; 完成到目标执行流的跳转
        bx r12
    Extern_ExecutionContext_transfer endp

end