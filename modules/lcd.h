/* 
 * File:   lcd.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef LCD_H
#define	LCD_H

#include <xc.h>
#include <stdint.h>

// LCD 핀 정의 (기초자료 참조)
#define LCD_RS      PORTAbits.RA7
#define LCD_RW      PORTAbits.RA6
#define LCD_E       PORTCbits.RC0
#define LCD_BL      PORTAbits.RA5
#define LCD_DATA    PORTB

#define TRIS_RS     TRISAbits.TRISA7
#define TRIS_RW     TRISAbits.TRISA6
#define TRIS_E      TRISCbits.TRISC0
#define TRIS_BL     TRISAbits.TRISA5
#define TRIS_DATA   TRISB

// LCD 명령어
#define LCD_CLEARDISPLAY 0x01
#define LCD_RETURNHOME   0x02
#define LCD_ENTRYMODESET 0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT  0x10
#define LCD_FUNCTIONSET  0x20
#define LCD_SETCGRAMADDR 0x40
#define LCD_SETDDRAMADDR 0x80

// LCD 함수 프로토타입
void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Char(char data);
void LCD_String(const char* str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Clear(void);
void LCD_Backlight(uint8_t state);
void LCD_PrintSpaces(uint8_t n); // 자기야! 이거 아주 유용한 저울(?)이야!

#endif	/* LCD_H */
