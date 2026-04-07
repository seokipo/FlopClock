#include "keyscan.h"
#include "buzzer.h"

// 리피트 타이밍 설정 (1ms interrupt 기준)
// 자기야! 버튼 속도를 더 빠르게! (대기 0.3초, 연타 0.1초)
#define REPEAT_START_DELAY  300  // 1ms * 300 = 0.3초
#define REPEAT_RATE         100  // 1ms * 100 = 100ms

bool flag_key_down = false;
bool flag_key_up = false;
bool flag_key_set = false;
bool flag_key_set_long = false;

// 디바운스 카운트
static uint16_t debounce_down = 0;
static uint16_t debounce_up = 0;
static uint16_t debounce_set = 0;
static bool set_long_processed = false; // 롱프레스 처리 완료 여부

// 키 눌림 플래그
static bool is_pressed_down = false;
static bool is_pressed_up = false;
static bool is_pressed_set = false;

void Key_Init(void) {
    // 핀 입력 설정은 System_Init에서 처리됨 (TRISC)
}

void Key_Scan(void) {
    // -------------------- DOWN Key (RC5 / SW1) --------------------
    if (KEY_DOWN == 0) {
        if (debounce_down < 1000) debounce_down++;
        
        // 연속 40회(40ms) 동안 유지되면 실제 누름 인정! (반응성 UP, 노이즈 OK)
        if (debounce_down == 40 && !is_pressed_down) {
            Buzzer_Beep(50);
            flag_key_down = true;
            is_pressed_down = true;
        }

        if (is_pressed_down) {
            static uint16_t repeat_down = 0;
            repeat_down++;
            if (repeat_down > REPEAT_START_DELAY) {
                if (((repeat_down - REPEAT_START_DELAY) % REPEAT_RATE) == 0) {
                    flag_key_down = true;
                }
            }
        }
    } else {
        debounce_down = 0;
        is_pressed_down = false;
    }

    // -------------------- UP Key (RC6 / SW2) --------------------
    if (KEY_UP == 0) {
        if (debounce_up < 1000) debounce_up++;
        
        if (debounce_up == 40 && !is_pressed_up) {
            Buzzer_Beep(50);
            flag_key_up = true;
            is_pressed_up = true;
        }

        if (is_pressed_up) {
            static uint16_t repeat_up = 0;
            repeat_up++;
            if (repeat_up > REPEAT_START_DELAY) {
                if (((repeat_up - REPEAT_START_DELAY) % REPEAT_RATE) == 0) {
                    flag_key_up = true;
                }
            }
        }
    } else {
        debounce_up = 0;
        is_pressed_up = false;
    }

    // -------------------- SET Key (RC7 / SW3) --------------------
    if (KEY_SET == 0) {
        if (debounce_set < 1000) debounce_set++;
        
        // 자기야! 1.5초(1500회) 정도면 충분히 길게 느껴질 거야! 
        if (debounce_set >= 1500 && !set_long_processed) {
            Buzzer_Beep(50);
            flag_key_set_long = true;
            set_long_processed = true;
        }
        is_pressed_set = true;
    } else {
        // 버튼을 뗐을 때 
        if (is_pressed_set) {
            // 최소 디바운스(40회=40ms) 이상 눌렸었다면 숏프레스 인정!
            if (!set_long_processed && debounce_set >= 40) {
                flag_key_set = true;
            }
        }
        debounce_set = 0;
        is_pressed_set = false;
        set_long_processed = false;
    }
}
