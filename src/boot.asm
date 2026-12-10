BITS 64

extern kmain

global _start
section .text
_start:
    xor rbp, rbp
    mov rsp, stack_start
    cld         ; clears the df bit
    call kmain

section .bss
align 16
stack_end:
resb 65536  ; 64KB of reserved memory
stack_start: