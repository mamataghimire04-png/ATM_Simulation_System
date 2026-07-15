#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <windows.h>
#include "utils.h"

void set_color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void reset_color(void) {
    set_color(COLOR_DEFAULT);
}

void clear_screen(void) {
    system("cls");
}

void print_line(char ch, int len) {
    for (int i = 0; i < len; i++) putchar(ch);
    putchar('\n');
}

void print_header(const char *title) {
    clear_screen();
    set_color(COLOR_CYAN);
    print_line('=', 50);
    /* Center the title */
    int title_len = (int)strlen(title);
    int padding   = (50 - title_len) / 2;
    for (int i = 0; i < padding; i++) putchar(' ');
    printf("%s\n", title);
    print_line('=', 50);
    reset_color();
    printf("\n");
}

/* Read PIN with * masking */
void read_pin(char *pin, int max_len) {
    int i = 0;
    char ch;
    while (i < max_len - 1) {
        ch = getch();
        if (ch == '\r' || ch == '\n') break;
        if (ch == '\b') {          /* backspace */
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else {
            pin[i++] = ch;
            putchar('*');
        }
    }
    pin[i] = '\0';
    putchar('\n');
}

void press_enter(void) {
    set_color(COLOR_YELLOW);
    printf("\n  Press Enter to continue...");
    reset_color();
    /* flush and wait */
    while (getchar() != '\n');
}

int confirm(const char *msg) {
    char ch;
    set_color(COLOR_YELLOW);
    printf("  %s (y/n): ", msg);
    reset_color();
    scanf(" %c", &ch);
    while (getchar() != '\n');
    return (ch == 'y' || ch == 'Y');
}
