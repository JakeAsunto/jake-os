CC = i686-elf-gcc
AS = nasm
LD = i686-elf-ld
OBJCOPY = i686-elf-objcopy
QEMU = qemu-system-i386

CFLAGS = -m32 -ffreestanding -nostdlib -Wall -Wextra -I./kernel -std=c99 -fno-builtin -fno-stack-protector
LDFLAGS = -m elf_i386 -T linker.ld

OBJ = build/kernel.o build/screen.o build/boot.o

all: build/kernel.elf

build/kernel.elf: $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

build/kernel.o: kernel/kernel.c kernel/screen.h
	$(CC) $(CFLAGS) -c $< -o $@

build/screen.o: kernel/screen.c kernel/screen.h
	$(CC) $(CFLAGS) -c $< -o $@

build/boot.o: boot/boot.asm
	$(AS) -f elf32 $< -o $@

clean:
	rm -rf build/*

run: build/kernel.elf
	$(QEMU) -kernel build/kernel.elf -m 128M -vga std

.PHONY: all clean run