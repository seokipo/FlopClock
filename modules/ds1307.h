/* 
 * File:   ds1307.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef DS1307_H
#define	DS1307_H

#include <xc.h>
#include <stdint.h>

typedef struct {
    uint8_t sec;
    uint8_t min;
    uint8_t hour;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;
} RTC_Time;

void RTC_Init(void);
void RTC_GetTime(RTC_Time* time);
void RTC_SetTime(RTC_Time* time);

// I2C 기본 함수
void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(uint8_t data);
uint8_t I2C_Read(uint8_t ack);

#endif	/* DS1307_H */
