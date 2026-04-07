#include "remote.h"

// 만능 리모컨 타이밍 (NEC & Samsung 모두 수용하도록 범위 넓힘)
// 리더 코드: 4.5ms High + 4.5ms Low (캡처는 핀 상태 반전에 따라 약 9000us)
// 비트 0: 560us High + 560us Low (약 1.12ms)
// 비트 1: 560us High + 1.69ms Low (약 2.25ms)
// 삼성은 NEC와 리더코드 High 구간만 다름 (NEC 9ms -> Samsung 4.5ms), 전체 리더는 9ms.

static volatile uint32_t received_data = 0;
static volatile uint8_t bit_count = 0;
static volatile bool data_ready = false;
static volatile bool repeat_ready = false;
static volatile uint16_t last_capture = 0;
static uint8_t last_valid_cmd = 0; // 자기야, 마지막 명령어를 기억해야 리피트가 정확해!
static volatile uint16_t last_data_ms = 0; 
static volatile uint16_t ms_counter = 0;    
static volatile bool leader_received = false; // 리더 신호를 받았는지 기억해!

void Remote_Init(void) {
    TRISCbits.TRISC1 = 1;   // RC1 Input
    CCP2CON = 0x04;         // Capture mode, every falling edge
    
    T1CON = 0x11;           // Timer1 ON, 1:2 Prescale (1 tick = 1us @ 8MHz)
    
    PIR2bits.CCP2IF = 0;    // Clear interrupt flag
    PIE2bits.CCP2IE = 1;    // Enable CCP2 interrupt
    INTCONbits.PEIE = 1;    // Enable Peripheral Interrupts
    INTCONbits.GIE = 1;     // Enable Global Interrupts
}

void Remote_Process(void) {
    if (CCP2IF) {
        uint16_t current_capture = (uint16_t)CCPR2;
        uint16_t duration = current_capture - last_capture;
        last_capture = current_capture;
        
        // duration 단위: 1us (TMR1 Prescale 1:2)
        // 삼성 리더(9000us) 또는 NEC 리더(13500us) 수용 (오차 범위 축소)
        if ((duration > 8500 && duration < 9500) || (duration > 13000 && duration < 14000)) {
            bit_count = 0;
            received_data = 0;
            data_ready = false;
            leader_received = true; // 리더 코드는 확실히 왔어!
        } else if ((duration > 6500 && duration < 7500) || (duration > 11000 && duration < 11800)) { // Repeat
            // 리피트 신호: 마지막 정상 데이터 수신 후 약 200ms 이내일 때만 유효함! (유령 키 원천 차단)
            uint16_t diff = ms_counter - last_data_ms;
            if (diff < 200) {
                repeat_ready = true;
            }
            bit_count = 0;
        } else if (duration > 1000 && duration < 1300) { // Bit 0 (Standard 1.125ms)
            received_data >>= 1;
            bit_count++;
        } else if (duration > 2000 && duration < 2500) { // Bit 1 (Standard 2.25ms)
            received_data >>= 1;
            received_data |= 0x80000000;
            bit_count++;
        }
        
        if (bit_count == 32) {
            data_ready = true;
            bit_count = 0;
        }
        
        CCP2IF = 0;
    }
}

// 이 함수는 1ms마다 외부에서 호출해줘야 해! (ISR의 TMR0 세션 등)
void Remote_Tick_1ms(void) {
    ms_counter++;
}

bool Remote_GetCommand(uint8_t *cmd) {
    bool dummy;
    return Remote_GetCommandExt(cmd, &dummy);
}

bool Remote_GetCommandExt(uint8_t *cmd, bool *is_repeat) {
    if (repeat_ready) {
        repeat_ready = false;
        if (last_valid_cmd == 0) return false;

        *cmd = last_valid_cmd;
        *is_repeat = true; // 리피트 신호임!
        return true; 
    }
    
    if (data_ready) {
        uint8_t data = (uint8_t)((received_data >> 16) & 0xFF);
        uint8_t data_inv = (uint8_t)((received_data >> 24) & 0xFF);
        uint16_t addr = (uint16_t)(received_data & 0xFFFF);

        // 주소 체크 유연화 (Samsung 0x2121, 0x0707, 0xE0E0 및 NEC Address 0x00FF 등 수용)
        if (data == (uint8_t)~data_inv) { 
            if (addr == 0x2121 || addr == 0x0707 || addr == 0xE0E0 || (addr & 0xFF) == (uint8_t)~((addr >> 8) & 0xFF)) { 
                *cmd = data;
                last_valid_cmd = data;
                *is_repeat = false; 
                last_data_ms = ms_counter; 
                data_ready = false;
                leader_received = false; 
                return true;
            }
        }
        data_ready = false; 
    }
    return false;
}

bool Remote_IsSignalActive(void) {
    // 100ms 동안 신호가 없으면 리셋 (노이즈 고착 방지)
    static uint16_t last_active_check = 0;
    if (ms_counter - last_active_check > 100) {
        Remote_ResetStatus();
    }
    if (bit_count > 0 || data_ready || leader_received) last_active_check = ms_counter;

    // 리더 신호와 함께 최소 2비트 이상이 유효하게 들어왔거나 패킷이 완성되면 진짜 신호! (고스트 차단)
    if ((leader_received && bit_count >= 2) || data_ready) {
        return true; 
    }
    return false;
}

void Remote_ResetStatus(void) {
    bit_count = 0;
    data_ready = false;
    leader_received = false;
    repeat_ready = false;
}
