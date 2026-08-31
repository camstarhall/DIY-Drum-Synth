#include "lcd1602.h"
#include "hardware/i2c.h"

#define LCD_ADDR 0x27
#define LCD_BACKLIGHT 0x08
#define ENABLE 0x04
#define LCD_CHR 1
#define LCD_CMD 0

static void lcd_write_byte(uint8_t val) {
    // screen and button functionality hangs on this function - to adjust
    uint8_t data = val | LCD_BACKLIGHT;
    i2c_write_timeout_us(i2c0, LCD_ADDR, &data, 1, false, 1000); // 1000 arg is timeout
}

static void lcd_toggle_enable(uint8_t val) {
    sleep_us(500);
    lcd_write_byte(val | ENABLE);
    sleep_us(500);
    lcd_write_byte(val & ~ENABLE);
    sleep_us(500);
}

static void lcd_send_byte(uint8_t val, int mode) {
    uint8_t high = mode | (val & 0xF0);
    uint8_t low  = mode | ((val << 4) & 0xF0);
    lcd_write_byte(high);
    lcd_toggle_enable(high);
    lcd_write_byte(low);
    lcd_toggle_enable(low);
}

void lcd_clear(void) {
    lcd_send_byte(0x01, LCD_CMD);
    sleep_ms(2);
}

void lcd_set_cursor(int row, int col) {
    int row_offsets[] = {0x00, 0x40};
    lcd_send_byte(0x80 | (col + row_offsets[row]), LCD_CMD);
}

void lcd_print(const char *s) {
    while (*s) lcd_send_byte(*s++, LCD_CHR);
}

void lcd_init(void) {
    sleep_ms(100); // delay init to allow power up

    lcd_send_byte(0x33, LCD_CMD);
    lcd_send_byte(0x32, LCD_CMD);
    lcd_send_byte(0x06, LCD_CMD);
    lcd_send_byte(0x0C, LCD_CMD);
    lcd_send_byte(0x28, LCD_CMD);
    lcd_clear();
    sleep_ms(5);
}