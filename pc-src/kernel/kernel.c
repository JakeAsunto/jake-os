// This will be compiled for 16-bit real mode

#include "screen.h"
/* void kmain() {
    // Direct VGA memory access
    char* video = (char*) 0xb8000;
    const char* msg = "Hello from C Kernel! My First Operating System. Created by Jake Torvalds\n";
    
    for (int i = 0; msg[i] != '\0'; i++) {
        video[i*2] = msg[i];
        video[i*2+1] = 0x07;
    }
    
    while(1);
}
*/

void kmain() {
	clear_screen();
    
        // === HEADER ===
    print_green("+-----------------------------------------+\n");
    print_yellow("|        JAKE OS v1.0                    |\n");
    print_green("|        Created by Jake Torvalds         |\n");
    print_green("+-----------------------------------------+\n\n");
    
    // === SYSTEM INFO ===
    print_blue("[*] System Information\n");
    print_white("    Architecture: i686 (32-bit)\n");
    print_white("    Mode: Protected Mode\n");
    print_white("    Memory: Direct VGA Access\n\n");
    
    // === DEMO: Integer Printing ===
    print_blue("[*] Integer Demo\n");
    print_white("    Counting from 0 to 10: ");
    for (int i = 0; i <= 10; i++) {
        print_int(i);
        print_white(" ");
    }
    print_white("\n\n");
    
    // === DEMO: Colored Numbers ===
    print_blue("[*] Colored Numbers\n");
    print_white("    ");
    for (int i = 0; i <= 15; i++) {
        print_int_colored(i, i % 15, 0);  // Color changes with value
        print_white(" ");
    }
    print_white("\n\n");
    
    // === DEMO: ASCII Art ===
    print_blue("[*] ASCII Art\n");
    print_yellow("      ██╗  ██╗███████╗██╗      ██╗      ██████╗ \n");
    print_green("      ██║  ██║██╔════╝██║      ██║     ██╔═══██╗\n");
    print_cyan("      ███████║█████╗  ██║      ██║     ██║   ██║\n");
    print_blue("      ██╔══██║██╔══╝  ██║      ██║     ██║   ██║\n");
    print_magenta("      ██║  ██║███████╗███████╗███████╗╚██████╔╝\n");
    print_red("      ╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝ ╚═════╝ \n\n");
    
    // === STATUS ===
    print_green("[+] System ready!\n");
    print_white("    Press Ctrl+Alt+Del to exit QEMU\n\n");
    
    // === COUNTER LOOP ===
    print_blue("[*] Live Counter (Press Ctrl+C to stop)\n");
    
    int counter = 0;
    while(1) {
        // Move cursor to a fixed position
        cursor_row = 18;
        cursor_col = 0;
        print_white("    Counter: ");
        print_int_colored(counter, COLOR_LIGHT_GREEN, COLOR_BLACK);
        print_white("  ");
        counter++;
        
        // Simple delay
        for (int i = 0; i < 1000000; i++);
    }
}