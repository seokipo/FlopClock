#include "ds1307.h"
#include "i2c.h"

// BCD 변환 함수
static uint8_t dec_to_bcd(uint8_t val) {
    return ((val / 10) << 4) | (val % 10);
}

static uint8_t bcd_to_dec(uint8_t val) {
    return ((val >> 4) * 10) + (val & 0x0F);
}

void RTC_Init(void) {
    I2C_Init();
}

void RTC_GetTime(RTC_Time* time) {
    I2C_Start();
    I2C_Write(0xD0); // DS1307 Address + Write
    I2C_Write(0x00); // Start from Seconds register
    I2C_Restart();   // Restart 🕵️‍♂️✨
    I2C_Write(0xD1); // DS1307 Address + Read
    
    time->sec = bcd_to_dec(I2C_Read(1) & 0x7F);
    time->min = bcd_to_dec(I2C_Read(1));
    time->hour = bcd_to_dec(I2C_Read(1) & 0x3F);
    time->day = bcd_to_dec(I2C_Read(1));
    time->date = bcd_to_dec(I2C_Read(1));
    time->month = bcd_to_dec(I2C_Read(1));
    time->year = bcd_to_dec(I2C_Read(0));
    I2C_Stop();
}

void RTC_SetTime(RTC_Time* time) {
    I2C_Start();
    I2C_Write(0xD0);
    I2C_Write(0x00);
    I2C_Write(dec_to_bcd(time->sec));
    I2C_Write(dec_to_bcd(time->min));
    I2C_Write(dec_to_bcd(time->hour));
    I2C_Write(dec_to_bcd(time->day));
    I2C_Write(dec_to_bcd(time->date));
    I2C_Write(dec_to_bcd(time->month));
    I2C_Write(dec_to_bcd(time->year));
    I2C_Stop();
}
