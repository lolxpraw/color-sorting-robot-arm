#ifndef LCD_H_
#define LCD_H_

#include "main.h"
#include "stdio.h"

// Các lệnh LCD
#define LCD_CLEARDISPLAY        0x01
#define LCD_RETURNHOME          0x02
#define LCD_ENTRYMODESET        0x04
#define LCD_DISPLAYCONTROL      0x08
#define LCD_CURSORSHIFT         0x10
#define LCD_FUNCTIONSET         0x20
#define LCD_SETCGRAMADDR        0x40
#define LCD_SETDDRAMADDR        0x80

// Cờ chế độ nhập
#define LCD_ENTRYRIGHT          0x00
#define LCD_ENTRYLEFT           0x02
#define LCD_ENTRYSHIFTINCREMENT 0x01
#define LCD_ENTRYSHIFTDECREMENT 0x00

// Cờ bật/tắt màn hình
#define LCD_DISPLAYON           0x04
#define LCD_DISPLAYOFF          0x00
#define LCD_CURSORON            0x02
#define LCD_CURSOROFF           0x00
#define LCD_BLINKON             0x01
#define LCD_BLINKOFF            0x00

// Cờ dịch chuyển
#define LCD_DISPLAYMOVE         0x08
#define LCD_CURSORMOVE          0x00
#define LCD_MOVERIGHT           0x04
#define LCD_MOVELEFT            0x00

// Cờ thiết lập chức năng
#define LCD_8BITMODE            0x10
#define LCD_4BITMODE            0x00
#define LCD_2LINE               0x08
#define LCD_1LINE               0x00
#define LCD_5x10DOTS            0x04
#define LCD_5x8DOTS             0x00

#ifdef __cplusplus
extern "C" {
#endif

// Nguyên mẫu hàm
void LCD_init(void);
void LCD_sendCmd(uint8_t cmd);
void LCD_sendChar(uint8_t ch);
void LCD_puts(char* str);
void LCD_clear(void);
void LCD_setCursor(uint8_t row, uint8_t col);
int  LCD_printf(const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* LCD_H_ */
