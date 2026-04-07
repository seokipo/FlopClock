#include "pwm.h"

#define _XTAL_FREQ 8000000

static uint16_t current_pr2 = 0;

void PWM_Init(void) {
    // 자기야, 초기화 때는 핀을 High로 딱 잡아서 꺼진 상태를 유지하고
    // CCP 모듈은 나중에 켤 거야. 이게 훨씬 안전해! 💖
    PORTCbits.RC2 = 1;      
    TRISCbits.TRISC2 = 0;   
    
    CCP1CON = 0x00;         // 초기에는 모듈 OFF
    T2CON = 0x06;           // Prescaler 16, TMR2 ON
}

void PWM_SetFrequency(uint16_t freq) {
    if (freq == 0) return;
    
    // PR2 = [Fosc / (Fpwm * 4 * Prescale)] - 1
    // N=16 기준: PR2 = [8,000,000 / (freq * 64)] - 1
    // 580Hz -> 861 - 1 = 214.5 (PR2=215? 579Hz)
    // 1000Hz -> 125 - 1 = 124
    
    float pr2_val = (8000000.0f / ((float)freq * 64.0f)) - 1.0f;
    current_pr2 = (uint16_t)pr2_val;
    PR2 = (uint8_t)current_pr2;
}

void PWM_SetDuty(uint16_t duty_x10) {
    // duty_x10: 0 ~ 1000 (0.0% ~ 100.0%)
    // CCPR1L:CCP1CON<5:4> = (DutyCycle% / 100) * 4 * (PR2 + 1)
    
    // 자기야, 요청대로 출력 반전! (Active Low)
    // 100% 설정 시 -> 0% 출력 (완전 Low = LED 켜짐/솔레노이드 작동)
    // 0% 설정 시 -> 100% 출력 (완전 High = 꺼짐)
    uint16_t inverted_duty = 1000 - duty_x10;
    
    uint32_t val = (uint32_t)inverted_duty * 4 * (current_pr2 + 1);
    val /= 1000;
    
    CCPR1L = (uint8_t)(val >> 2);
    CCP1CONbits.DC1B = (uint8_t)(val & 0x03);
    
    // 자기야, PWM_Stop에서 CCP1CON을 0으로 꺼버렸으니까
    // 여기서 다시 모듈을 켜줘야 재시작이 잘 돼! 💖
    CCP1CON = 0x0C;         // PWM 모듈 재활성화
    TRISCbits.TRISC2 = 0;   // 신호 출력 시작
}

void PWM_Stop(void) {
    // PWM 모듈 정지 (일반 I/O 핀으로 전환)
    CCP1CON = 0x00; 
    
    // Active Low 방식이므로, 정지 시 High를 출력해야 부하가 꺼짐
    PORTCbits.RC2 = 1;      // Output High
    TRISCbits.TRISC2 = 0;   // Output Mode
}
