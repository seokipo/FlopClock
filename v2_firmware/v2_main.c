/* 
 * FlopClock V2.0 'Next-Gen Brain' Main Engine 🛰️🚀🌌
 * Target: PIC16F18855 Sharp Pointed Needle Edition
 */

#include "v2_config.h"
#include "v2_pps.h"
#include "v2_led_driver.h"
#include "v2_font.h"
#include "custom_data.h" // GUI 내보내기 설정 동기화 🛰️🏗️✨

// --- Celestial Macros & Enums 🏹 ---
#define R(c) (unsigned char)((c >> 16) & 0xFF)
#define G(c) (unsigned char)((c >> 8) & 0xFF)
#define B(c) (unsigned char)(c & 0xFF)
typedef enum {
    MODE_ANALOG,
    MODE_DIGITAL,
    MODE_TEXT,
    MODE_SCATTER
} POV_MODE;

POV_MODE current_mode = MODE_ANALOG;
unsigned int current_year = 2026;
unsigned char current_month = 4, current_day = 6;
unsigned char current_hour = 16, current_min = 25, current_sec = 0;
char display_text[16] = "FLOPCLOCK V2.0";

// --- Hall Sensor Sync 🛰️ ---
volatile unsigned int spoke_count = 0;
volatile bit new_rotation_flag = 0;

void __interrupt() ISR_Handler(void) {
    if (INTF) { // RB0 External Interrupt (Hall Sensor) 🛡️
        spoke_count = 0;
        new_rotation_flag = 1;
        INTF = 0;
    }
}

// --- Pointed Needle Logic (C-Version) 🗡️✨ ---
void Render_Analog(int angle) {
    LED_Clear_Spoke();
    
    // Angle Calculations (0-359)
    int ha = (current_hour % 12) * 30 + (current_min / 2);
    int ma = current_min * 6;
    int sa = current_sec * 6;
    
    // Hour Needle (Tapered: 6 to 1 deg) 💪
    int dh = abs(angle - ha); if(dh > 180) dh = 360 - dh;
    for(int i=0; i<7; i++) {
        float th = 6.0 - (i * 5.0 / 6.0);
        if(dh < th) LED_Set_Pixel(i, 58, 130, 246); // Blue
    }
    
    // Minute Needle (Tapered: 4 to 1 deg) 📏
    int dm = abs(angle - ma); if(dm > 180) dm = 360 - dm;
    for(int i=0; i<10; i++) {
        float th = 4.0 - (i * 3.0 / 9.0);
        if(dm < th) LED_Set_Pixel(i, 255, 255, 255); // White
    }
    
    // Second Needle (Tapered: 2 to 0.5 deg) 🏹
    int ds = abs(angle - sa); if(ds > 180) ds = 360 - ds;
    for(int i=0; i<13; i++) {
        float th = 2.0 - (i * 1.5 / 12.0);
        if(ds < th) LED_Set_Pixel(i, R(COL_SEC), G(COL_SEC), B(COL_SEC)); 
    }
    
    // --- V3.2.6 & V3.2.7 Upgrade: Optional Analog Calendar Background 🕵️‍♂️📅 ---
    if(SHOW_ANALOG_DATE == 1) {
        const char* date_str = "2026-04-07"; // RTC에서 가져오는 걸로 추후 수정 🛰️
        const char* week_str = "TUESDAY";    // RTC에서 요일 가져오는 로직 추가 예정
        int sv = 15;
        
        // 1. Top Date (Centered at 0 deg) 🏹
        int date_len = 10;
        int st_ang_date = (360 + 0 - (date_len * sv / 2)) % 360;
        
        for(int i=0; i < date_len; i++) {
            unsigned char f_idx = Get_Font_Index(date_str[i]);
            for(int col=0; col<5; col++) {
                unsigned char bm = FONT_MAP[f_idx][col];
                for(int w=0; w<2; w++) {
                    int char_ang = (st_ang_date + i * sv + col * 2 + w) % 360;
                    if(angle == char_ang) {
                        // Top-OUT, Bottom-IN (Upright at 12) 🛡️
                        unsigned char dr = R(COL_DATE), dg = G(COL_DATE), db = B(COL_DATE);
                        if(bm & (1 << 0)) { LED_Set_Pixel(11, dr, dg, db); LED_Set_Pixel(10, dr, dg, db); }
                        if(bm & (1 << 1)) { LED_Set_Pixel(9, dr, dg, db); }
                        if(bm & (1 << 2)) { LED_Set_Pixel(8, dr, dg, db); }
                        if(bm & (1 << 3)) { LED_Set_Pixel(7, dr, dg, db); LED_Set_Pixel(6, dr, dg, db); }
                        if(bm & (1 << 4)) { LED_Set_Pixel(5, dr, dg, db); }
                        if(bm & (1 << 5)) { LED_Set_Pixel(4, dr, dg, db); }
                        if(bm & (1 << 6)) { LED_Set_Pixel(3, dr, dg, db); LED_Set_Pixel(2, dr, dg, db); }
                    }
                }
            }
        }

        // 2. Bottom Weekday (Centered at 180 deg) 🕐🌈
        int week_len = 7;
        int st_ang_week = (360 + 180 + (week_len * sv / 2)) % 360;
        
        for(int i=0; i < week_len; i++) {
            unsigned char f_idx = Get_Font_Index(week_str[i]);
            for(int col=0; col<5; col++) {
                unsigned char bm = FONT_MAP[f_idx][col];
                for(int w=0; w<2; w++) {
                    int char_ang = (st_ang_week - i * sv - col * 2 - w + 360) % 360;
                    if(angle == char_ang) {
                        // Top-IN, Bottom-OUT (Upright at 6) 🏹✨
                        unsigned char wr = R(COL_TIME), wg = G(COL_TIME), wb = B(COL_TIME);
                        if(bm & (1 << 0)) { LED_Set_Pixel(3, wr, wg, wb); LED_Set_Pixel(2, wr, wg, wb); }
                        if(bm & (1 << 1)) { LED_Set_Pixel(4, wr, wg, wb); }
                        if(bm & (1 << 2)) { LED_Set_Pixel(5, wr, wg, wb); }
                        if(bm & (1 << 3)) { LED_Set_Pixel(6, wr, wg, wb); LED_Set_Pixel(7, wr, wg, wb); }
                        if(bm & (1 << 4)) { LED_Set_Pixel(8, wr, wg, wb); }
                        if(bm & (1 << 5)) { LED_Set_Pixel(9, wr, wg, wb); }
                        if(bm & (1 << 6)) { LED_Set_Pixel(11, wr, wg, wb); LED_Set_Pixel(10, wr, wg, wb); }
                    }
                }
            }
        }
    }
}

// --- Bold Split Digital Rendering Engine (Top: Date / Bottom: Time) 🛰️🚀 ---
void Render_Split_Digital(int angle) {
    LED_Clear_Spoke();
    const char* date_str = "2026-04-06";
    const char* time_str = "16:25:00";
    
    // 1. Date (Top Arc: Centered at 0 deg, LTR, Bold, Bottom-IN)
    int date_len = 10; int sv = 12;
    int st_ang_date = (360 + 0 - (date_len * sv / 2)) % 360;
    
    for(int i=0; i < date_len; i++) {
        unsigned char f_idx = Get_Font_Index(date_str[i]);
        for(int col=0; col<5; col++) {
            unsigned char bm = FONT_MAP[f_idx][col];
            for(int w=0; w<2; w++) { // Bold Width 2x 🏹
                int char_ang = (st_ang_date + i * sv + col*2 + w) % 360;
                if(angle == char_ang) {
                    // Top-OUT, Bottom-IN Layout (Upright at 12)
                    if(bm & (1 << 0)) { LED_Set_Pixel(11, R(COL_DATE), G(COL_DATE), B(COL_DATE)); LED_Set_Pixel(10, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 1)) { LED_Set_Pixel(9, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 2)) { LED_Set_Pixel(8, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 3)) { LED_Set_Pixel(7, R(COL_DATE), G(COL_DATE), B(COL_DATE)); LED_Set_Pixel(6, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 4)) { LED_Set_Pixel(5, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 5)) { LED_Set_Pixel(4, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                    if(bm & (1 << 6)) { LED_Set_Pixel(3, R(COL_DATE), G(COL_DATE), B(COL_DATE)); LED_Set_Pixel(2, R(COL_DATE), G(COL_DATE), B(COL_DATE)); }
                }
            }
        }
    }
    
    // 2. Time (Bottom Arc: Centered at 180 deg, Bottom-OUT, Mirror Fix) 🕐🌈
    int time_len = 8;
    int st_ang_time = (360 + 180 + (time_len * sv / 2)) % 360;
    
    for(int i=0; i < time_len; i++) {
        unsigned char f_idx = Get_Font_Index(time_str[i]);
        for(int col=0; col<5; col++) {
            unsigned char bm = FONT_MAP[f_idx][col];
            for(int w=0; w<2; w++) {
                int char_ang = (st_ang_time - i * sv - col * 2 - w + 360) % 360;
                if(angle == char_ang) {
                    // Top-IN, Bottom-OUT Layout (Upright at 6) - Time Color Apply! 🏹✨
                    unsigned char tr = R(COL_TIME), tg = G(COL_TIME), tb = B(COL_TIME);
                    if(bm & (1 << 0)) { LED_Set_Pixel(3, tr, tg, tb); LED_Set_Pixel(2, tr, tg, tb); }
                    if(bm & (1 << 1)) { LED_Set_Pixel(4, tr, tg, tb); }
                    if(bm & (1 << 2)) { LED_Set_Pixel(5, tr, tg, tb); }
                    if(bm & (1 << 3)) { LED_Set_Pixel(6, tr, tg, tb); LED_Set_Pixel(7, tr, tg, tb); }
                    if(bm & (1 << 4)) { LED_Set_Pixel(8, tr, tg, tb); }
                    if(bm & (1 << 5)) { LED_Set_Pixel(9, tr, tg, tb); }
                    if(bm & (1 << 6)) { LED_Set_Pixel(11, tr, tg, tb); LED_Set_Pixel(10, tr, tg, tb); }
                }
            }
        }
    }
}

// --- Main Celestial Loop 🛰️ ---
void main(void) {
    SYSTEM_Initialize();
    PPS_Initialize();
    LED_Driver_Initialize();
    
    // Hall Sensor Interrupt Setup (RA7) 🛡️
    TRISA7 = 1; ANSELA7 = 0; // RA7 as Digital Input
    INTPPS = 0x07; // RA7 -> INT
    INTCONbits.GIE = 1;
    INTCONbits.PEIE = 1;
    INTEDG = 0; // Falling Edge
    INTE = 1;   // Enable External Interrupt

    while (1) {
        // POV Rendering Engine Loop 🎞️
        // 회전 속도에 상관없이 홀 센서 동기화에 따라 도포
        for(int angle=0; angle < 360; angle += 5) { // 72 Spokes for WS2812 Timing
            switch(current_mode) {
                case MODE_ANALOG: Render_Analog(angle); break;
                case MODE_DIGITAL: Render_Split_Digital(angle); break;
                // TODO: Add Text/Scatter logic 🚀
            }
            LED_Show_Spoke();
            __delay_us(100); // Wait for PCB to rotate 5 degrees
        }
    }
}
