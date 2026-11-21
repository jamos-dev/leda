#include "vmm.h"
#include "arch.h"
#include "multiboot.h"
#include "panic.h"
#include "printk.h"
#include <stddef.h>
#include <stdint.h>

extern uint8_t kernel_phys_start;
extern uint8_t kernel_phys_end;

uint8_t pageframe_bitmap[PAGE_COUNT_4G / 8];

static void debug(multiboot_info_t *mb_info) {
    printk("Memory lower: %uKB\n", mb_info->mem_lower);
    printk("Memory upper: %uKB\n", mb_info->mem_upper);
    printk("Boot loader name: %s\n", mb_info->boot_loader_name);
    printk("Modules count: %u\n", mb_info->mods_count);
    /* printk("mmap_addr: %x, mmap_len: %u, sz: %u", mb_info->mmap_addr, mb_info->mmap_length,
           sizeof(multiboot_memory_map_t)); */
    int mmap_items_count = mb_info->mmap_length / sizeof(multiboot_memory_map_t);
    multiboot_memory_map_t *memory_map = (multiboot_memory_map_t *)mb_info->mmap_addr;
    printk("Memory map:\n");
    for (int i = 0; i < mmap_items_count; ++i) {
        /* BUG: I found bug with printk when formatting multiple values */
        /* printk("Addr: %x, size: %u, len: %u, type: %u\n", memory_map->addr, memory_map->size, memory_map->len,
               memory_map->type); */
        printk("addr: 0x%x", memory_map->addr);
        printk(", size: %u", memory_map->size);
        printk(", len: %u", memory_map->len);
        printk(", type: %u\n", memory_map->type);
        memory_map++;
    }
    printk("Kernel start: 0x%x\n", &kernel_phys_start);
    printk("Kernel end: 0x%x\n", &kernel_phys_end);
}

void vmm_init(multiboot_info_t *mb_info) {
    uint32_t pg, pt_idx, mmap_idx, total_page_count, mmap_items_count;
    uint32_t *pt;

    printk("Initializing vmm\n");

    total_page_count = mb_info->mem_upper * 1024 / PAGE_SIZE;

    /* Mark real physical memory as available */
    for (pg = 0; pg < total_page_count / 8; ++pg) {
        pageframe_bitmap[pg] = 0;
    }

    /* Mark unexistent physical memory as unavailable */
    for (pg = total_page_count / 8; pg < PAGE_COUNT_4G / 8; ++pg) {
        pageframe_bitmap[pg] = 0xFF;
    }

    /* Mark first MB and kernel as used memory */
    for (pg = 0; pg <= PAGE_INDEX((uint32_t)&kernel_phys_end); ++pg) {
        SET_PAGEFRAME_USED(pageframe_bitmap, pg);
    }

    mmap_items_count = mb_info->mmap_length / sizeof(multiboot_memory_map_t);
    multiboot_memory_map_t *memory_map = (multiboot_memory_map_t *)mb_info->mmap_addr;
    for (mmap_idx = 0; mmap_idx < mmap_items_count; ++mmap_idx) {
        if (memory_map->type != MULTIBOOT_MEMORY_AVAILABLE) {
            for (pg = PAGE_INDEX(memory_map->addr); pg < PAGE_INDEX(memory_map->addr + memory_map->len); ++pg) {
                SET_PAGEFRAME_USED(pageframe_bitmap, pg);
            }
        }
        memory_map++;
    }

    pt = (uint32_t *)vmm_alloc_frame();
    printk("pd address: 0x%x, pt address: 0x%x\n", &kernel_page_directory, pt);
    if (!pt) {
        panic("not enough memory for kernel page table");
    }

    for (pt_idx = 0; pt_idx < 1024; ++pt_idx) {
        pt[pt_idx] = (pt_idx * PAGE_SIZE) | PG_PRESENT | PG_WRITE;
    }

    for (int i = 0; i < 4; ++i) {
        printk("pt[%u]=%x\n", i, pt[i]);
    }

    kernel_page_directory[0] = (uint32_t)pt | PG_PRESENT | PG_WRITE;

    for (int i = 0; i < 4; ++i) {
        printk("pd[%u]=%x\n", i, kernel_page_directory[i]);
    }

    // panic("debug");
    change_page_directory((uint32_t)&kernel_page_directory);
    enable_paging();

    debug(mb_info);
}

// TODO: optimize
uint32_t vmm_alloc_frame() {
    uint32_t page_idx;
    for (page_idx = 0; page_idx < PAGE_COUNT_4G; ++page_idx) {
        if (!IS_PAGEFRAME_USED(pageframe_bitmap, page_idx)) {
            printk("Allocating frame, idx=%u, address=%x\n", page_idx, page_idx * PAGE_SIZE);
            return page_idx * PAGE_SIZE;
        }
    }
    return 0;
}
