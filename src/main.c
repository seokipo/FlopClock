/* 
 * File:   main.c (POV Edition)
 * Author: Antigravity
 * Target: PIC16F886 (FlopClock)
 * Created: 2026-04-02
 */

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "config.h"
#include "../modules/lunar.h"
#include "../modules/remote.h"
#include "custom_data.h"

// POV Engine State 🏹✨
volatile uint16_t current_slice = 0;
volatile uint16_t rotation_time = 0;
volatile DispMode currentMode = MODE_TEXT;
volatile uint8_t brightness = 2; // 0~3

// RTC & Data placeholders
RTC_Time currentTime;
LunarDate currentLunar;

// --- POV On-the-fly Renderer (ISR Optimization) 🕵️‍♂️✨ ---
uint32_t GetSliceData(DispMode mode, uint16_t angle) {
    uint32_t output = 0;
    
    if (mode == MODE_ANALOG) {
        uint16_t h_ang = (currentTime.hour % 12) * 15;
        uint16_t m_ang = currentTime.min * 3;
        uint16_t s_ang = currentTime.sec * 3;
        
        if (abs(angle - h_ang) < 2) output |= 0x00007FFF;
        if (abs(angle - m_ang) < 1) output |= 0x00FFFFFF;
        if (abs(angle - s_ang) < 1) output |= 0x1FFFFFFF;
    } 
    else if (mode == MODE_DIGITAL) {
        // 자기야! 디지털 숫자를 5슬라이스씩 쪼개서 출력하는 로직이야! 🕵️‍♂️✨
        // (간단하게 90~110도 사이에서 시간만 표시하는 예시)
        if (angle >= 80 && angle < 120) {
            uint8_t digit_idx = (angle - 80) / 6;
            uint8_t slice_idx = (angle - 80) % 6;
            if (slice_idx < 5) {
                // 시/분 중 하나를 선택해서 폰트 출력
                output = font_digits[currentTime.hour / 10][slice_idx];
            }
        }
    }
    else if (mode == MODE_TEXT) {
        if (angle > 140 && angle < 160) output = 0x1555555;
    }
    
    return output;
}

void POV_Init(void) {
    TRISA = 0x80; // RA7 Input
    TRISB = 0x00; 
    ANSEL = 0; ANSELH = 0;
    T1CON = 0x11; 
    T2CON = 0x04; PR2 = 250;
    PIE1bits.TMR2IE = 1;
    OPTION_REGbits.INTEDG = 0;
    INTCONbits.INTE = 1;
    INTCONbits.GIE = 1;
    INTCONbits.PEIE = 1;
}

void main(void) {
    OSCCON = 0x71; // 8MHz Internal OSC
    POV_Init();
    Remote_Init();
    
    while(1) {
        uint8_t cmd = 0;
        bool is_repeat = false;
        
        // 리모컨 처리 (자기야! 여기서 모드가 휙휙 바뀐다! 🏹)
        if (Remote_GetCommandExt(&cmd, &is_repeat)) {
            if (cmd == 0x14) currentMode = MODE_TEXT;     // 녹화 (Text)
            else if (cmd == 0x19) currentMode = MODE_ANALOG; // 재생 (Analog)
            else if (cmd == 0x1E) currentMode = MODE_DIGITAL; // 화면표시 (Digital)
            else if (cmd == 0x16) brightness = (brightness + 1) % 4; // 밝기 (Pause)
        }
        
        // 날짜 갱신 (음력 포함!) 🏹💖
        if (currentTime.sec == 0) {
            SolarToLunar(currentTime.year, currentTime.month, currentTime.date, &currentLunar);
        }
        
        __delay_ms(100);
    }
}
9; else reserve_start_min[set_rev_idx]--; }
            else if (currentState == STATE_SET_RESERVE_STOP_HOUR) { if (reserve_stop_hour[set_rev_idx] == 0) reserve_stop_hour[set_rev_idx] = 23; else reserve_stop_hour[set_rev_idx]--; }
            else if (currentState == STATE_SET_RESERVE_STOP_MIN) { if (reserve_stop_min[set_rev_idx] == 0) reserve_stop_min[set_rev_idx] = 59; else reserve_stop_min[set_rev_idx]--; }
            else if (currentState == STATE_SET_REV_ACTIVE) reserve_active[set_rev_idx] = false;
            else if (currentState == STATE_SET_ANNI_MONTH) { if (input_anni_month <= 1) input_anni_month = 12; else input_anni_month--; }
            else if (currentState == STATE_SET_ANNI_DAY) { uint8_t max_d = GetMaxDate(currentTime.year, input_anni_month); if (input_anni_day <= 1) input_anni_day = max_d; else input_anni_day--; }
            else if (currentState == STATE_SET_ANNI_TYPE) input_anni_type = !input_anni_type;
            else if (currentState == STATE_SET_ANNI_NAME) {
                char c = input_anni_name[anni_name_cursor];
                if (c == ' ') c = '9'; else if (c == '0') c = 'z'; else if (c == 'a') c = 'Z'; else if (c == 'A') c = ' '; else c--;
                input_anni_name[anni_name_cursor] = c;
            }
            else if (currentState == STATE_ANNIVERSARY) { 
                // 하(Down) 버튼: 커서를 아래로! ⬇️
                if (anni_cursor < 11) anni_cursor++;
                // 화면 스크롤 처리
                if (anni_cursor >= anni_view_offset + 2) anni_view_offset = anni_cursor - 1;
                if (anni_view_offset > 10) anni_view_offset = 10;
            }
            else if (currentState == STATE_RESERVATION) { reserve_active[set_rev_idx] = false; Settings_SaveReserveActive(set_rev_idx); }
        }
    }
}
void ProcessKeyInput(void) {
    bool event_up = false, event_down = false;
    bool event_set_long = false, event_set_short = false;
    bool event_next = false, event_prev = false;
    bool event_res = false;

    // 검증된 리코컨 및 본체 버튼 이벤트 수집
    Collect_Remote_Events(&event_up, &event_down, &event_set_long, &event_set_short, &event_next, &event_prev, &event_res);
    Collect_Key_Events(&event_up, &event_down, &event_set_long, &event_set_short);

    if ((is_alarm_ringing || is_reserving) && currentState == STATE_NORMAL) {
        if (event_up || event_down || event_set_long || event_set_short || event_next || event_prev || event_res) { 
            is_alarm_ringing = false;
            is_reserving = false;
            alarm_triggered_this_minute = true; 
            
            // 자기야! 모든 예약 슬롯에 대해 현재 시간 범위 내면 무음 처리를 걸어버려! 🔇
            uint16_t now_val = (uint16_t)currentTime.hour * 60 + currentTime.min;
            for(int i=0; i<4; i++) {
                if (reserve_active[i]) {
                    uint16_t start_val = (uint16_t)reserve_start_hour[i] * 60 + reserve_start_min[i];
                    uint16_t stop_val = (uint16_t)reserve_stop_hour[i] * 60 + reserve_stop_min[i];
                    bool in_range = false;
                    if (start_val < stop_val) { if (now_val >= start_val && now_val < stop_val) in_range = true; }
                    else if (start_val > stop_val) { if (now_val >= start_val || now_val < stop_val) in_range = true; }
                    if (in_range) reserve_silenced[i] = true;
                }
            }
            Buzzer_Beep(0); 
            
            // 자기야! 여기서 바로 리턴하면 첫 번째 누름에는 "소리 끄기"만 딱 수행돼! 🛑
            display_dirty = true;
            setting_timeout_timer = 0;
            return; 
        }
    }

    // 유효한 입력이 있으면 타이머 리셋 및 화면 갱신 예약! 🚀
    if (event_set_long || event_set_short || event_up || event_down || event_next || event_prev || event_res) {
        setting_timeout_timer = 0;
        isBlinkOn = true; blink_pause_timer = 5; display_dirty = true;

        if (event_res) {
            if (currentState == STATE_NORMAL) { currentState = STATE_RESERVATION; set_rev_idx = 0; }
            else if (currentState == STATE_RESERVATION) { currentState = STATE_ANNIVERSARY; anni_view_offset = 0; }
            else currentState = STATE_NORMAL;
            LCD_Clear(); 
        }

        Do_Set_Action(event_set_long, event_set_short);
        Do_Navigation_Action(event_next, event_prev);
        Do_Adjustment_Action(event_up, event_down);
    }
    
    if (currentState >= STATE_SET_YEAR && currentState <= STATE_SET_MIN) {
        uint8_t md = GetMaxDate(set_year, set_month); 
        if (set_date > md) set_date = md;
    }
}

void main(void) {
    System_Init();
    uint16_t loop_count = 0;
    uint8_t last_sec = 0xFF; 
    
    while(1) {
        if (!backlightOn && loop_count > 200) { 
            LCD_Backlight(1); 
            backlightOn = true; 
        }
        
        ProcessKeyInput();
        
        if (loop_count % 40 == 0) { // 40ms 주기로 동작
            if (currentState == STATE_NORMAL) {
                if (rev_select_timer > 0) {
                    rev_select_timer--;
                    if (rev_select_timer == 0) display_dirty = true;
                }
                
                RTC_GetTime(&currentTime);
                
                if (currentTime.sec != last_sec) {
                    last_sec = currentTime.sec;
                    currentDayOfWeek = GetDayOfWeek(currentTime.year, currentTime.month, currentTime.date);
                    SolarToLunar(currentTime.year, currentTime.month, currentTime.date, &currentLunar);
                    display_dirty = true;
                    
                    if (currentTime.sec == 0) {
                        if (alarm_enabled && !alarm_triggered_this_minute) {
                            if (currentTime.hour == alarm_hour && currentTime.min == alarm_min) {
                                is_alarm_ringing = true;
                                alarm_triggered_this_minute = true;
                            }
                        }
                    } else {
                        alarm_triggered_this_minute = false;
                    }
                    
                    // [예약 체크]
                    is_reserving = false;
                    uint16_t now_val = (uint16_t)currentTime.hour * 60 + currentTime.min;
                    for(int i=0; i<4; i++) {
                        if (reserve_active[i]) {
                            uint16_t start_val = (uint16_t)reserve_start_hour[i] * 60 + reserve_start_min[i];
                            uint16_t stop_val = (uint16_t)reserve_stop_hour[i] * 60 + reserve_stop_min[i];
                            bool in_range = false;
                            if (start_val < stop_val) { if (now_val >= start_val && now_val < stop_val) in_range = true; }
                            else if (start_val > stop_val) { if (now_val >= start_val || now_val < stop_val) in_range = true; }
                            
                            if (in_range) { if (!reserve_silenced[i]) is_reserving = true; }
                            else reserve_silenced[i] = false;
                        } else reserve_silenced[i] = false;
                    }
                }
            } // end of if (currentState == STATE_NORMAL)

            // [알람/예약 소리 출력]
            if (is_alarm_ringing || is_reserving) {
                if (++alarm_beep_timer > 6) {
                    alarm_beep_timer = 0;
                    Buzzer_Beep(is_reserving ? 200 : 100);
                }
            } else alarm_beep_timer = 0;

            if (currentState != STATE_NORMAL) {
                if (++setting_timeout_timer > 375) { // 15초 타임아웃
                    setting_timeout_timer = 0;
                    currentState = STATE_NORMAL;
                    display_dirty = true;
                }
                
            }
            
        } // end of if (loop_count % 40 == 0)

        // 자기야! 깜빡임(Blink) 로직을 40ms 블록 밖으로 꺼내서 더 정확하고 빠르게 만들었어! ✨
        if (blink_pause_timer > 0) blink_pause_timer--;
        if ((loop_count % 150) == 0) { // 150ms 주기로 아주 경쾌하게 반짝여!
            isBlinkOn = !isBlinkOn; 
            display_dirty = true; 
        }

        if (display_dirty) { 
            Update_Display(); 
            display_dirty = false; 
        }
        
        __delay_ms(1);
        loop_count++;
    } // end of while(1)
} // end of main
