global loader                  ; Make the loader label visible to the linker
extern kernel_main             ; Tell Assembly that kernel_main is defined in a C file

MAGIC_NUMBER equ 0x1BADB002     ; Multiboot magic number required by GRUB
FLAGS        equ 0x0            ; Set Multiboot flags to zero
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS) ; Calculate checksum so the header is valid

section .text                  ; Tell the assembler that executable code follows
align 4                        ; Align the next data to a 4-byte boundary

    dd MAGIC_NUMBER            ; Store the Multiboot magic number
    dd FLAGS                   ; Store the Multiboot flags
    dd CHECKSUM                ; Store the calculated checksum

loader:                        ; Entry point where GRUB starts executing our kernel
    cli                        ; Disable CPU interrupts during initial setup
    mov esp, stack_top         ; Set ESP to the top of our reserved stack memory
    and esp, 0xFFFFFFF0         ; Align the stack pointer to a 16-byte boundary
    call kernel_main           ; Call the main C function
    

.loop:                         ; Create a label for an infinite loop
    jmp .loop                  ; Stay here forever after kernel_main returns

section .bss                   ; Section for uninitialised memory
align 16                       ; Align the stack memory to a 16-byte boundary

stack_bottom:                  ; Mark the beginning of the stack
    resb 16384                 ; Reserve 16,384 bytes (16 KB) for the stack

stack_top:                     ; Mark the top/end of the reserved stack