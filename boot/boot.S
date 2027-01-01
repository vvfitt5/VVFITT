/* VVFITT OS: 32-bit Multiboot2 entry point with framebuffer request.
 * GRUB loads this kernel in 32-bit protected mode.
 */
.section .multiboot,"a"
.align 8
mb2_header:
    .long 0xe85250d6
    .long 0
    .long mb2_header_end - mb2_header
    .long -(0xe85250d6 + 0 + (mb2_header_end - mb2_header))

    /* Request a linear 800x600x32 framebuffer from the bootloader. */
    .short 5
    .short 1
    .long 20
    .long 800
    .long 600
    .long 32
    .balign 8

    /* End tag. */
    .short 0
    .short 0
    .long 8
mb2_header_end:

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .text
.global _start
.type _start, @function
_start:
    cli
    mov $stack_top, %esp

    /* Multiboot2: EAX = boot magic, EBX = info structure address.
       Pass them to kernel_main(magic, info_address) using cdecl. */
    push %ebx
    push %eax
    call kernel_main

halt:
    hlt
    jmp halt
.size _start, . - _start

.section .note.GNU-stack,"",@progbits
