#ifndef LEDA_VMM_H
#define LEDA_VMM_H

#include "multiboot.h"
#include <stdint.h>

#define PG_PRESENT 0x00000001
#define PG_WRITE 0x00000002

#define PAGE_SIZE 0x1000
#define PAGE_COUNT_4G 0x100000

#define PAGE_INDEX(addr) ((addr) >> 12)

#define SET_PAGEFRAME_USED(bitmap, page_index) bitmap[(uint32_t)page_index / 8] |= (1 << ((uint32_t)page_index % 8))
#define SET_PAGEFRAME_UNUSED(bitmap, paddr) bitmap[((uint32_t)paddr / PAGE_SIZE) / 8] &= ~(1 << (((uint32_t)paddr / PAGE_SIZE) % 8))
#define IS_PAGEFRAME_USED(bitmap, page_index) (bitmap[(uint32_t)page_index / 8] & (1 << ((uint32_t)page_index % 8)))

#define KERNEL_VIRTUAL_BASE 0xC0000000
#define KERNEL_PD_INDEX (KERNEL_VIRTUAL_BASE / PAGE_SIZE / 1024)

extern uint32_t *kernel_page_directory;

void vmm_init(multiboot_info_t *mb_info);
uint32_t vmm_alloc_frame();

#endif
