#include <stdint.h>

#include "console.h"
#include "gdt.h"
#include "idt.h"
#include "multiboot.h"
#include "panic.h"
#include "printk.h"
#include "vmm.h"

typedef void (*func_t)();

void kmain(multiboot_info_t *mb_info) {

    console_initialize();
    console_clear();
    printk("Console initialized\n");
    printk("Test %u, %d\n", 1, 20);

    gdt_init();
    printk("GDT initialized\n");

    idt_init();
    printk("IDT initialized\n");

    // void (*tmp)() = (void *)(0x0000dead);
    // tmp();

    vmm_init(mb_info);

    while (1)
        ;
}
