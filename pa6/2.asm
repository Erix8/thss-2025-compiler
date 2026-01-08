.386
.model flat, C
.stack 4096

include msvcrt.inc
includelib msvcrt.lib

.data
targetStr BYTE "ABCDE", 10 DUP(0)  ; 目标字符串
sourceStr BYTE "FGH", 0            ; 源字符串
fmt db "%s", 0Ah, 0                ; 与参考代码格式对齐（带换行）

.code
; 核心函数：字符串连接
Str_concat PROC
    push ebp
    mov ebp, esp
    push esi
    push edi

    mov edi, [ebp+8]    ; target地址
find_end:
    cmp BYTE PTR [edi], 0
    je concat_start
    inc edi
    jmp find_end

concat_start:
    mov esi, [ebp+12]   ; source地址
copy_loop:
    mov al, [esi]
    cmp al, 0
    je copy_end
    mov [edi], al
    inc esi
    inc edi
    jmp copy_loop

copy_end:
    mov BYTE PTR [edi], 0  ; 终止符
    pop edi
    pop esi
    mov esp, ebp
    pop ebp
    ret
Str_concat ENDP

; 主函数
main proc
    ; 输出源字符串
    push offset sourceStr
    push offset fmt
    call crt_printf
    add esp, 8

    ; 输出连接前的target
    push offset targetStr
    push offset fmt
    call crt_printf
    add esp, 8

    ; 调用连接函数
    push offset sourceStr
    push offset targetStr
    call Str_concat
    add esp, 8

    ; 输出连接后的target
    push offset targetStr
    push offset fmt
    call crt_printf
    add esp, 8

    ret
main endp
end main