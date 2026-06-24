#include "vga.h"

#define VGA_ADDRESS 0xb8000
#define MAX_COLS 80
#define MAX_ROWS 25
#define WHITE_ON_BLACK 0x0f

static int cursor_row = 0;
static int cursor_col = 0;

static int get_offset(int col, int row) {
    return (row * MAX_COLS + col) * 2;
}

void clear_screen(void) {
    char *vga = (char *) VGA_ADDRESS;
    for (int i = 0; i < MAX_COLS * MAX_ROWS * 2; i += 2) {
        vga[i] = ' ';
        vga[i + 1] = WHITE_ON_BLACK;
    }
    cursor_row = 0;
    cursor_col = 0;
}

void print_string(char *str) {
    char *vga = (char *) VGA_ADDRESS;
    int i = 0;
    while (str[i] != 0) {
        if (str[i] == '\n') {
            cursor_row++;
            cursor_col = 0;
        } else {
            int offset = get_offset(cursor_col, cursor_row);
            vga[offset] = str[i];
            vga[offset + 1] = WHITE_ON_BLACK;
            cursor_col++;
            if (cursor_col >= MAX_COLS) {
                cursor_col = 0;
                cursor_row++;
            }
        }
        i++;
    }
}
