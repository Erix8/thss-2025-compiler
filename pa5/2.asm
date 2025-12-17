.386
.model flat, C
.stack 4096

include msvcrt.inc
includelib msvcrt.lib

.data
vala dword 0h  ; 4字节
valb sword 0h  ; 2字节
valc byte 0h   ; 1字节
format db "%d %d %d", 0Ah, 0

.code
main proc
    ; 计算各变量字节数（使用TYPE运算符）
    invoke crt_printf, offset format, TYPE vala, TYPE valb, TYPE valc
    ret
main endp
end main