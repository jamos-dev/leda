# Toolchain (overridable via environment)
CC      ?= i686-elf-gcc
LD      ?= i686-elf-ld
ASM     ?= nasm

# C flags
CFLAGS  := -std=gnu99 -nostdlib -fno-builtin -ffreestanding -m32 -Wall -Wextra -g3
# ASM flags
ASFLAGS := -felf

# Linker flags: --nmagic disables page-aligned sections, -Ttext sets kernel load address
LDFLAGS := -melf_i386 -nostdlib

# QEMU
QEMU    ?= qemu-system-i386
QEMU_FLAGS := -d int,cpu_reset -no-reboot

# Output
KERNEL  := leda

# Directories
KDIR    := kernel
OBJDIR  := build

# Collect sources recursively
SRCS_C  := $(shell find $(KDIR) -name '*.c')
SRCS_ASM := $(shell find $(KDIR) -name '*.asm')

# Object files → build/
OBJS_C  := $(patsubst $(KDIR)/%.c,$(OBJDIR)/%.o,$(SRCS_C))
OBJS_ASM := $(patsubst $(KDIR)/%.asm,$(OBJDIR)/%.o,$(SRCS_ASM))
OBJS    := $(OBJS_ASM) $(OBJS_C)

# Include path for headers
CFLAGS += -I$(KDIR)

.PHONY: all clean qemu run

all: $(KERNEL)

$(KERNEL): $(OBJS)
	@echo "(LD)  $@"
	@$(LD) $(LDFLAGS) -T $(KDIR)/linker.ld -o $@ $(OBJS)

# C → build/
$(OBJDIR)/%.o: $(KDIR)/%.c
	@mkdir -p $(@D)
	@echo "(CC)  $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# ASM → build/
$(OBJDIR)/%.o: $(KDIR)/%.asm
	@mkdir -p $(@D)
	@echo "(ASM) $<"
	@$(ASM) $(ASFLAGS) $< -o $@

clean:
	@echo "(CLEAN)"
	@rm -rf $(OBJDIR) $(KERNEL)

qemu:
	@$(QEMU) $(QEMU_FLAGS) -kernel $(KERNEL)

run: qemu
