/* 
 * File:   lunar.c
 * Author: Antigravity
 * Target: PIC16F1947
 * Created: 2026-02-09
 */

#include "lunar.h"

// Lunar Data encoded as 20-bit values in a 32-bit array (unsigned long)
// bits 0-11: 1 if month has 30 days, 0 if 29 days
// bits 12-15: index of leap month (0 if none)
// bits 16-19: days in leap month (1 if 30 days, 0 if 29 days)
// Data source: Common Lunar Tables for 2000-2050
static const uint32_t lunar_info[] = {
    0x0c960, 0x0e954, 0x0d4a0, 0x0da50, 0x07552, 0x056c0, 0x0abb7, 0x025d0, 0x092d0, 0x0cab5, // 2000 - 2009
    0x0a950, 0x0b4a0, 0x1b4a3, 0x0b550, 0x055d9, 0x04ba0, 0x0a5b0, 0x05575, 0x052b0, 0x0a950, // 2010 - 2019
    0x0b954, 0x06aa0, 0x0ad50, 0x06b52, 0x04b60, 0x0a6e6, 0x0a570, 0x05270, 0x06a65, 0x0d930, // 2020 - 2029
    0x05aa0, 0x0b6a3, 0x096d0, 0x04afb, 0x04ae0, 0x0a4d0, 0x1d0d6, 0x0d250, 0x0d520, 0x0dd45, // 2030 - 2039
    0x0b6a0, 0x096d0, 0x055b2, 0x049b0, 0x0a577, 0x0a4b0, 0x0b250, 0x1b255, 0x06d40, 0x0ada0, // 2040 - 2049
    0x18b43                                                                                 // 2050
};

// Base Solar-Lunar offset: 2000-01-01 (Solar) is 1999-11-24 (Lunar)
// Total days from base (1900 or 1970) would be safer, but we use 2000-01-01 as 0.
// Solar date 2000-02-05 is Lunar 2000-01-01 (Year 2000 start)
#define BASE_YEAR 2000
const uint16_t month_days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static bool is_leap_year(uint16_t year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

static uint16_t get_solar_total_days(uint8_t year, uint8_t month, uint8_t date) {
    // 2000년(y=0)부터 해당 연도 전날까지의 총 일수를 루프 없이 계산! 🕵️‍♂️✨
    uint16_t days = (uint16_t)year * 365 + (year + 3) / 4;
    uint16_t fullYear = 2000 + year;
    
    // 이 달의 전날까지의 일수 합산
    for (uint8_t m = 1; m < month; m++) {
        days += month_days[m];
        if (m == 2 && is_leap_year(fullYear)) days++;
    }
    
    return days + (date - 1);
}

static uint8_t get_lunar_month_days(uint16_t yIdx, uint8_t month) {
    // bits 15(1월) ~ 4(12월)
    return (lunar_info[yIdx] & (0x8000L >> (month - 1))) ? 30 : 29;
}

static uint8_t get_lunar_leap_month(uint16_t yIdx) {
    // bits 0-3
    return (uint8_t)(lunar_info[yIdx] & 0xf);
}

static uint8_t get_lunar_leap_days(uint16_t yIdx) {
    // bit 16
    return (lunar_info[yIdx] & 0x10000) ? 30 : 29;
}

static uint16_t get_lunar_year_days(uint16_t yIdx) {
    uint16_t days = 348; // 12 * 29
    // bits 15 ~ 4: 12 months
    for (uint32_t i = 0x8000; i >= 0x10; i >>= 1) {
        if (lunar_info[yIdx] & i) days++;
    }
    uint8_t leapMonth = get_lunar_leap_month(yIdx);
    if (leapMonth > 0) days += get_lunar_leap_days(yIdx);
    return days;
}

void SolarToLunar(uint8_t sYear, uint8_t sMonth, uint8_t sDate, LunarDate *lunar);

uint8_t GetDayOfWeek(uint8_t sYear, uint8_t sMonth, uint8_t sDate) {
    // Sakamoto's Algorithm (Extremely compact and stable for embedded)
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    
    uint16_t y = 2000 + sYear;
    if (sMonth < 3) y -= 1;
    
    // Result: 0:Sun, 1:Mon, 2:Tue, 3:Wed, 4:Thu, 5:Fri, 6:Sat
    return (y + y/4 - y/100 + y/400 + t[sMonth-1] + sDate) % 7;
}

void SolarToLunar(uint8_t sYear, uint8_t sMonth, uint8_t sDate, LunarDate *lunar) {
    // Total days from 2000-01-01
    // Note: Lunar 2000-01-01 corresponds to Solar 2000-02-05
    uint16_t offset = get_solar_total_days(sYear, sMonth, sDate);
    
    // 2000-01-01 is 35 days BEFORE 2000-02-05
    // So if offset < 35, it's actually 1999 (out of range/previous year)
    // We adjust starting point to Solar 2000-02-05
    const uint8_t START_OFFSET = 35; 
    
    if (offset < START_OFFSET) {
        // Simple fallback or handle 1999 if needed.
        // For now, let's just return 1/1
        lunar->month = 1; lunar->date = 1; lunar->isLeap = false;
        return;
    }
    
    offset -= START_OFFSET;
    
    uint16_t yIdx = 0;
    uint16_t yearDays = get_lunar_year_days(yIdx);
    
    while (offset >= yearDays && yIdx < 50) {
        offset -= yearDays;
        yIdx++;
        yearDays = get_lunar_year_days(yIdx);
    }
    
    uint8_t leapMonth = get_lunar_leap_month(yIdx);
    bool leapHandled = false;
    uint8_t m;
    
    for (m = 1; m <= 12; m++) {
        uint8_t days;
        if (leapMonth > 0 && m == (leapMonth + 1) && !leapHandled) {
            days = get_lunar_leap_days(yIdx);
            m--; // Repeat this month index but mark as leap
            leapHandled = true;
        } else {
            days = get_lunar_month_days(yIdx, m);
        }
        
        if (offset < days) break;
        offset -= days;
    }
    
    lunar->month = m;
    lunar->date = offset + 1;
    lunar->isLeap = leapHandled;
}
