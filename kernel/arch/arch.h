#ifndef LEDA_ARCH_H
#define LEDA_ARCH_H

#include <stdint.h>

void change_page_directory(uint32_t pd_address);
void enable_paging();

#endif
