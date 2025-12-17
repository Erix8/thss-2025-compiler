.386
.model flat, C
.stack 4096

include msvcrt.inc
includelib msvcrt.lib

.data
varA dword 5
varB dword 6
sum DWORD 0
product DWORD 0
format db "%d %d", 0Ah, 0

.code
main proc
    ; 计算varA + varB
    mov eax, varA
    add eax, varB
    mov sum, eax

    ; 计算varA * varB
    mov eax, varA
    imul varB
    mov product, eax

    ; 输出结果
    invoke crt_printf, offset format, sum, product
    ret
main endp
end main