#include "panic.h"
#include "printk.h"

__attribute((noreturn)) void panic(char *msg) {
    printk("!!Kernel panic: %s", msg);
    while (1)
        ;
}
