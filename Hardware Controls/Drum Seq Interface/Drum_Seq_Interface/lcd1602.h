#ifndef LCD1602_H
#define LCD1602_H

#include "pico/stdlib.h"

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(int row, int col);
void lcd_print(const char *s);

#endif