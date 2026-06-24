#include "vga.h"
#include "serial.h"

void kernel_main(void) {
    serial_init();
    serial_print("Hello from the kernel! (serial)\n");
    serial_print("boot.asm -> protected mode -> C kernel all worked.\n");

    clear_screen();
    print_string("Hello from the kernel!\n");
    print_string("boot.asm -> protected mode -> C kernel all worked.\n");

    while (1) {
        // halt loop
    }
}
