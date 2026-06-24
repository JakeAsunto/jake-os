// kernel/screen.c - VGA screen functions
#include "screen.h"

#define VGA_ADDRESS 0xb8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// Global cursor position
int cursor_row = 0;
int cursor_col = 0;

void clear_screen() {
    char* video = (char*) VGA_ADDRESS;
    
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i += 2) {
        video[i] = ' ';
        video[i+1] = (COLOR_BLACK << 4) | COLOR_WHITE;
    }
    
    cursor_row = 0;
    cursor_col = 0;
}

void print_char(char c, int row, int col, char color) {
    char* video = (char*) VGA_ADDRESS;
    int index = (row * VGA_WIDTH + col) * 2;
    video[index] = c;
    video[index + 1] = color;
}

void print_string(const char* str) {
    char color = (COLOR_BLACK << 4) | COLOR_WHITE;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_row++;
            cursor_col = 0;
            continue;
        }
        
        if (cursor_col >= VGA_WIDTH) {
            cursor_row++;
            cursor_col = 0;
        }
        
        if (cursor_row >= VGA_HEIGHT) {
            cursor_row = VGA_HEIGHT - 1;
        }
        
        print_char(str[i], cursor_row, cursor_col, color);
        cursor_col++;
    }
}

void print_colored(const char* str, char fg_color, char bg_color) {
    char color = (COLOR_BLACK << 4) | fg_color;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_row++;
            cursor_col = 0;
            continue;
        }
        
        if (cursor_col >= VGA_WIDTH) {
            cursor_row++;
            cursor_col = 0;
        }
        
        if (cursor_row >= VGA_HEIGHT) {
            cursor_row = VGA_HEIGHT - 1;
        }
        
        print_char(str[i], cursor_row, cursor_col, color);
        cursor_col++;
    }
}

// Color helper functions
void print_red(const char* str) {
    print_colored(str, COLOR_RED, COLOR_BLACK);
}

void print_green(const char* str) {
    print_colored(str, COLOR_GREEN, COLOR_BLACK);
}

void print_yellow(const char* str) {
    print_colored(str, COLOR_YELLOW, COLOR_BLACK);
}

void print_blue(const char* str) {
    print_colored(str, COLOR_BLUE, COLOR_BLACK);
}

void print_white(const char* str) {
    print_colored(str, COLOR_WHITE, COLOR_BLACK);
}

void print_cyan(const char* str) {
    print_colored(str, COLOR_CYAN, COLOR_BLACK);
}

void print_magenta(const char* str) {
    print_colored(str, COLOR_MAGENTA, COLOR_BLACK);
}

void print_int(int num) {
    char buffer[32];
    int i = 0;
    int is_negative = 0;
    
    if (num == 0) {
        print_char('0', cursor_row, cursor_col, COLOR_BLACK | (COLOR_WHITE << 4));
        cursor_col++;
        return;
    }
    
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }
    
    if (is_negative) {
        buffer[i++] = '-';
    }
    
    for (int j = i - 1; j >= 0; j--) {
        print_char(buffer[j], cursor_row, cursor_col, (COLOR_BLACK << 4) | COLOR_WHITE);
        cursor_col++;
    }
}

void print_int_colored(int num, char fg_color, char bg_color) {
    char color = (COLOR_BLACK << 4) | fg_color;
    char buffer[32];
    int i = 0;
    int is_negative = 0;
    
    if (num == 0) {
        print_char('0', cursor_row, cursor_col, color);
        cursor_col++;
        return;
    }
    
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }
    
    if (is_negative) {
        buffer[i++] = '-';
    }
    
    for (int j = i - 1; j >= 0; j--) {
        print_char(buffer[j], cursor_row, cursor_col, color);
        cursor_col++;
    }
}