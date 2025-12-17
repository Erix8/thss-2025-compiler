.386
.model flat, C
.stack 4096

include msvcrt.inc
includelib msvcrt.lib

.data
myArray WORD 20 DUP(?)  ; 20个WORD类型元素，每个2字节
format db "%d", 0Ah, 0

.code
main proc
    ; 计算数组总字节数（LENGTHOF * TYPE）
    invoke crt_printf, offset format, (LENGTHOF myArray) * (TYPE myArray)
    ret
main endp
end main