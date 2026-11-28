ALGN  		equ 1 << 0
MEMINFO 	equ 1 << 1
FLAGS 		equ ALGN | MEMINFO
MAGIC 		equ 0x1BADB002
CHECKSUM	equ - (MAGIC + FLAGS)

KERNEL_VIRTUAL_BASE equ 0xC0000000
KERNEL_PAGE_NUMBER equ 768 ;(KERNEL_VIRTUAL_BASE >> 22)

extern kmain

section .data
align 0x1000
global kernel_page_directory
kernel_page_directory:
	dd 0x00000003
	times (KERNEL_PAGE_NUMBER - 1) dd 0
	dd 0x00000003
	times (1024 - KERNEL_PAGE_NUMBER - 1) dd 0

section .multiboot
align 4

dd	MAGIC
dd	FLAGS
dd	CHECKSUM

section .bss
align 16

stack_bottom: 
resb 16384
stack_top:

section .text
global _start
	
_start:
	mov	esp, stack_top

	; call 	_init
  cli
  push    ebx
	call 	kmain

	cli
hang:	hlt
	jmp hang

