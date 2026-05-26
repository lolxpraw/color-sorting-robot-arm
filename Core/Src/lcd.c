#include "stm32f1xx_hal.h"  // hoặc đúng header theo dòng STM32 bạn dùng
#include "stdio.h"
#include "stdarg.h"
#include "string.h"

extern I2C_HandleTypeDef hi2c1;
#define LCD_I2C_ADDRESS (0x27 << 1)  // Địa chỉ I2C, thường là 0x27 hoặc 0x3F

#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

void LCD_I2C_send(uint8_t data) {
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDRESS, &data, 1, HAL_MAX_DELAY);
    HAL_Delay(1);
}

void LCD_write4bits(uint8_t data) {
    LCD_I2C_send(data | LCD_ENABLE);
    LCD_I2C_send(data & ~LCD_ENABLE);
}

void LCD_sendByte(uint8_t data, uint8_t mode) {
    uint8_t high = (data & 0xF0) | LCD_BACKLIGHT | mode;
    uint8_t low  = ((data << 4) & 0xF0) | LCD_BACKLIGHT | mode;

    LCD_write4bits(high);
    LCD_write4bits(low);
}

void LCD_sendCmd(uint8_t cmd) {
    LCD_sendByte(cmd, 0x00);
}

void LCD_sendChar(uint8_t data) {
    LCD_sendByte(data, LCD_RS);
}

void LCD_puts(char * str) {
    while(*str) {
        LCD_sendChar(*str++);
    }
}

void LCD_init() {
    HAL_Delay(50);
    LCD_write4bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(5);
    LCD_write4bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(1);
    LCD_write4bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(10);
    LCD_write4bits(0x20 | LCD_BACKLIGHT); // 4-bit mode

    LCD_sendCmd(0x28); // 4-bit, 2 line
    LCD_sendCmd(0x08); // display off
    LCD_sendCmd(0x01); // clear
    HAL_Delay(2);
    LCD_sendCmd(0x06); // entry mode
    LCD_sendCmd(0x0C); // display on, cursor off
}

void LCD_clear() {
    LCD_sendCmd(0x01);
    HAL_Delay(2);
}

void LCD_setCursor(uint8_t row, uint8_t col) {
    const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    LCD_sendCmd(0x80 | (col + row_offsets[row]));
}

int LCD_printf(const char* fmt, ...) {
    va_list args;
    char buffer[64];
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    LCD_puts(buffer);
    return strlen(buffer);
}
