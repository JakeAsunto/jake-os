// kernel/screen.h - Screen functions header
#ifndef SCREEN_H
#define SCREEN_H

// VGA colors - available to all files
#define COLOR_BLACK 0
#define COLOR_BLUE 1
#define COLOR_GREEN 2
#define COLOR_CYAN 3
#define COLOR_RED 4
#define COLOR_MAGENTA 5
#define COLOR_BROWN 6
#define COLOR_LIGHT_GREY 7
#define COLOR_DARK_GREY 8
#define COLOR_LIGHT_BLUE 9
#define COLOR_LIGHT_GREEN 10
#define COLOR_LIGHT_CYAN 11
#define COLOR_LIGHT_RED 12
#define COLOR_LIGHT_MAGENTA 13
#define COLOR_LIGHT_BROWN 14
#define COLOR_WHITE 15
#define COLOR_YELLOW 14
#define COLOR_LIGHT_YELLOW 15

// Basic screen functions
void clear_screen(void);
void print_string(const char* str);
void print_char(char c, int row, int col, char color);

// Colored text functions
void print_colored(const char* str, char fg_color, char bg_color);
void print_red(const char* str);
void print_green(const char* str);
void print_yellow(const char* str);
void print_blue(const char* str);
void print_white(const char* str);
void print_cyan(const char* str);
void print_magenta(const char* str);

// Integer printing
void print_int(int num);
void print_int_colored(int num, char fg_color, char bg_color);

// Cursor control (so kernel.c can use cursor_row/cursor_col)
extern int cursor_row;
extern int cursor_col;

#endif