#include <stdint.h>

#include "console/console.h"
#include "arch/gdt.h"
#include "interrupt/idt.h"
#include "multiboot.h"
#include "printk.h"
#include "mm/vmm.h"

typedef void (*func_t)();

void kmain(multiboot_info_t *mb_info) {
    console_initialize();
    console_clear();
    printk("Console initialized\n");

    gdt_init();
    printk("GDT initialized\n");

    idt_init();
    printk("IDT initialized\n");

    vmm_init(mb_info);
    printk("VMM initialized\n");

    while (1)
        ;
}
