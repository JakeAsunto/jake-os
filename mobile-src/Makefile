ASM = nasm
CC = clang
LD = ld.lld

CFLAGS = -target i686-elf -ffreestanding -fno-pie -fno-stack-protector -nostdlib -c

all: os-image.bin

os-image.bin: boot.bin kernel.bin
	cat boot.bin kernel.bin > os-image.bin
	truncate -s 32256 os-image.bin

boot.bin: boot/boot.asm
	$(ASM) -f bin boot/boot.asm -o boot.bin

kernel.bin: kernel_entry.o kernel.o vga.o serial.o
	$(LD) -m elf_i386 -T linker.ld -o kernel.bin kernel_entry.o kernel.o vga.o serial.o --oformat binary

serial.o: kernel/serial.c
	$(CC) $(CFLAGS) kernel/serial.c -o serial.o

kernel_entry.o: kernel/kernel_entry.asm
	$(ASM) -f elf32 kernel/kernel_entry.asm -o kernel_entry.o

kernel.o: kernel/kernel.c
	$(CC) $(CFLAGS) kernel/kernel.c -o kernel.o

vga.o: kernel/vga.c
	$(CC) $(CFLAGS) kernel/vga.c -o vga.o

run: os-image.bin
	qemu-system-x86_64 -drive format=raw,file=os-image.bin -display none -serial mon:stdio

clean:
	rm -f *.bin *.o
