global memset, strlen
global gdt_load, idt_load
global change_page_directory, enable_paging

memset:
    mov edi, [esp + 4]
    mov al, [esp + 8]
    mov ecx, [esp + 12]

    rep stosb

    mov ax, [esp + 8]

    ret

strlen:
    mov esi, [esp + 4]
    xor ecx, ecx
    cld

.next:
    lodsb
    inc ecx
    or al, al
    jnz .next

    mov eax, ecx
    dec eax

    ret

gdt_load:
	mov	eax, [esp + 4]
	lgdt [eax]

	mov	ax, 0x10
	mov	ds, ax
	mov	es, ax
	mov	fs, ax
	mov	gs, ax
	mov	ss, ax

	jmp	0x08:.flush

.flush:
	ret

idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ;sti
    ret

change_page_directory:
    mov eax, [esp + 4]
    mov cr3, eax
    ret

enable_paging:
    mov eax, cr0
    or eax, 0x80000000
    mov cr0, eax
    ret

