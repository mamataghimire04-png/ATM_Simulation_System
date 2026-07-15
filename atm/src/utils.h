#ifndef UTILS_H
#define UTILS_H

#include <windows.h>

/* Console colors */
#define COLOR_DEFAULT  7
#define COLOR_CYAN     11
#define COLOR_GREEN    10
#define COLOR_RED      12
#define COLOR_YELLOW   14
#define COLOR_WHITE    15
#define COLOR_MAGENTA  13

void  set_color(int color);
void  reset_color(void);
void  clear_screen(void);
void  print_line(char ch, int len);
void  print_header(const char *title);
void  read_pin(char *pin, int max_len);
void  press_enter(void);
int   confirm(const char *msg);

#endif
