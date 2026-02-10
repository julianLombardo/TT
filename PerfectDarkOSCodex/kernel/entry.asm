BITS 32
GLOBAL _start
EXTERN kmain

_start:
    mov esp, 0x90000
    call kmain
.hang:
    hlt
    jmp .hang
