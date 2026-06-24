; boot/boot.asm - Multiboot bootloader (ELF format)
section .multiboot
align 4
    dd 0x1BADB002      ; Magic number
    dd 0x03            ; Flags
    dd -(0x1BADB002+0x03) ; Checksum

section .text
global start
global _start
extern kmain           ; Our C function

start:
    mov esp, stack_top
    call kmain
    cli
    hlt

_start:
    jmp start

section .bss
align 16
stack_bottom:
    resb 16384
stack_top: