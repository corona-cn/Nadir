option casemap:none
.code

public Extern_ExecutionContext_transfer
    Extern_ExecutionContext_transfer proc
        ; 保存当前执行上下文的浮点/向量寄存器状态
        movdqu xmmword ptr [eax + 000h], xmm6
        movdqu xmmword ptr [eax + 010h], xmm7

        ; 保存当前执行上下文的通用寄存器状态
        mov dword ptr [eax + 024h], ebx
        mov dword ptr [eax + 028h], esi
        mov dword ptr [eax + 02Ch], edi
        mov dword ptr [eax + 030h], ebp

        ; 保存当前执行流的栈位置
        mov dword ptr [eax + 020h], esp

        ; 保存当前执行上下文所属线程的栈范围与异常链
        mov ecx, fs:[000h]
        mov dword ptr [eax + 034h], ecx
        mov ecx, fs:[004h]
        mov dword ptr [eax + 038h], ecx
        mov ecx, fs:[008h]
        mov dword ptr [eax + 03Ch], ecx

        ; 将目标执行上下文的浮点/向量寄存器状态加载到当前执行上下文
        movdqu xmm6, xmmword ptr [edx + 000h]
        movdqu xmm7, xmmword ptr [edx + 010h]

        ; 将目标执行上下文的通用寄存器状态加载到当前执行上下文
        mov ebx, dword ptr [edx + 024h]
        mov esi, dword ptr [edx + 028h]
        mov edi, dword ptr [edx + 02Ch]
        mov ebp, dword ptr [edx + 030h]

        ; 将目标执行上下文所属线程的栈范围与异常链加载到当前执行上下文
        mov ecx, dword ptr [edx + 034h]
        mov fs:[000h], ecx
        mov ecx, dword ptr [edx + 038h]
        mov fs:[004h], ecx
        mov ecx, dword ptr [edx + 03Ch]
        mov fs:[008h], ecx

        ; 将目标执行流的栈位置加载到当前执行流
        mov esp, dword ptr [edx + 020h]

        ; 完成到目标执行流的跳转
        ret
    Extern_ExecutionContext_transfer endp

end