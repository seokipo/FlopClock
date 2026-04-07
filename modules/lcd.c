#include "lcd.h"

void LCD_Init(void) {
    // 포트 방향 설정
    TRIS_RS = 0;
    TRIS_RW = 0;
    TRIS_E = 0;
    TRIS_BL = 0;
    TRIS_DATA = 0x00;

    LCD_BL = 0; // 초기 백라이트 OFF
    LCD_RW = 0; // 항상 Write 모드 사용

    __delay_ms(50); // 전원 안정화 대기

    // LCD 초기화 시퀀스 (8-bit)
    LCD_Command(0x38); // Function Set: 8-bit, 2-line (20x4 also uses this), 5x8 dots
    __delay_ms(5);
    LCD_Command(0x38);
    __delay_us(150);
    LCD_Command(0x38);
    
    LCD_Command(0x0C); // Display ON, Cursor OFF, Blink OFF
    LCD_Command(0x06); // Entry Mode: Increment, No Shift
    LCD_Command(0x01); // Clear Display
    __delay_ms(2);
}

void LCD_Command(uint8_t cmd) {
    LCD_E = 0;
    LCD_RS = 0;     // Command 모드
    LCD_RW = 0;
    LCD_DATA = cmd;
    __delay_us(10);  // Setup time (5us -> 10us)
    LCD_E = 1;
    __delay_us(10);  // Pulse width (5us -> 10us)
    LCD_E = 0;
    __delay_ms(3);   // 명령어 처리 대기 (2ms -> 3ms)
}

void LCD_Char(char data) {
    LCD_E = 0;
    LCD_RS = 1;     // Data 모드
    LCD_RW = 0;
    LCD_DATA = data;
    __delay_us(10);  // Setup time
    LCD_E = 1;
    __delay_us(10);  // Pulse width
    LCD_E = 0;
    __delay_us(200); // 200us면 어떤 LCD든 충분해! (느린 LCD 대응)
}

void LCD_String(const char* str) {
    while (*str) {
        LCD_Char(*str++);
    }
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t address;
    switch (row) {
        case 0: address = 0x00 + col; break;
        case 1: address = 0x40 + col; break;
        case 2: address = 0x14 + col; break;
        case 3: address = 0x54 + col; break;
        default: address = 0x00;
    }
    LCD_Command(LCD_SETDDRAMADDR | address);
    __delay_ms(10); // 자기야! 커서 이동 후 숨 고를 시간을 10ms로 확 늘렸어! '20' 나와야해!
}

void LCD_Clear(void) {
    LCD_Command(LCD_CLEARDISPLAY);
    __delay_ms(2);
}

void LCD_Backlight(uint8_t state) {
    if (state) LCD_BL = 1;
    else LCD_BL = 0;
}

// 자기야! 메모리 아끼려고 공백 출력 함수를 새로 만들었어! 🕵️‍♂️✨
void LCD_PrintSpaces(uint8_t n) {
    while (n--) LCD_Char(' ');
}
