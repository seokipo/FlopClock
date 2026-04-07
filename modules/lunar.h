/* 
 * File:   lunar.h
 * Author: Antigravity
 * Target: PIC16F1947
 * Created: 2026-02-09
 */

#ifndef LUNAR_H
#define	LUNAR_H

#include <stdint.h>
#include <stdbool.h>

// Structure to hold Lunar Date
typedef struct {
    uint8_t month;
    uint8_t date;
    bool isLeap; // Whether the month is a leap month
} LunarDate;

/**
 * Get Day of Week from Solar Date
 * @return 0:Sun, 1:Mon, ..., 6:Sat
 */
uint8_t GetDayOfWeek(uint8_t sYear, uint8_t sMonth, uint8_t sDate);

/**
 * Convert Solar Date to Lunar Date
 * @param sYear  Solar Year (2000-2050)
 * @param sMonth Solar Month (1-12)
 * @param sDate  Solar Date (1-31)
 * @param lunar  Pointer to LunarDate structure to store result
 */
void SolarToLunar(uint8_t sYear, uint8_t sMonth, uint8_t sDate, LunarDate *lunar);

#endif	/* LUNAR_H */
