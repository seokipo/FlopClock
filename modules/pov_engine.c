#include "pov_engine.h"

// POV 상태 변수
volatile uint16_t pov_period = 0;      // 1회전에 걸린 Timer 1 값
volatile uint16_t slice_threshold = 0; // 슬라이스당 Timer 1 값
volatile uint8_t current_slice = 0;    // 현재 출력 중인 슬라이스 번호
volatile bool pov_ready = false;

// 180 슬라이스 (2도 해상도) 기준
// 자기야! 8MHz(2MIPS)라서 180도조차 조금 벅차지만, 최적화해서 넣어볼게! 🕵️‍♂️✨
static uint8_t display_buffer[POV_SLICES][4]; // 25픽셀을 4바이트(32비트)로 표현

void POV_Init(void) {
    // 1. 홀 센서 (Sync) 입력 설정: RA7 (IOC)
    TRISAbits.TRISA7 = 1;
    ANSELbits.ANS7 = 0;  // Digital input
    IOCA7 = 1;           // Interrupt on change enable for RA7
    IOCIE = 1;           // Global IOC enable
    
    // 2. Timer 1 설정 (RPM 측정용)
    // 8MHz -> Fosc/4 = 2MHz. 1:8 Prescaler -> 250kHz (4us per tick)
    // 17.5ms (57Hz) = 4375 ticks. 16비트 타이머에 넉넉히 들어감! 🕵️‍♂️✨
    T1CON = 0b00110000;  // 1:8 Prescaler, Timer1 Off
    TMR1H = 0; TMR1L = 0;
    T1CONbits.TMR1ON = 1;
    
    // 3. Timer 2 설정 (슬라이스 트리거용)
    // Timer 2는 PR2와 비교하여 인터럽트 발생
    T2CON = 0b00000100;  // 1:1 Postscaler, 1:1 Prescaler, Timer2 On
    PR2 = 255;           // 초기값
    TMR2IE = 1;          // Timer2 Interrupt Enable
    
    // 4. LED 포트 설정
    TRISB = 0x00;        // D0-D7 Anodes
    TRISAbits.TRISA0 = 0; // D8
    TRISAbits.TRISA1 = 0; // D9
    TRISAbits.TRISA2 = 0; // D10
    TRISAbits.TRISA3 = 0; // D11
    TRISAbits.TRISA4 = 0; // D12
    
    TRISCbits.TRISC5 = 0; // RED
    TRISCbits.TRISC6 = 0; // GREEN
    TRISCbits.TRISC7 = 0; // BLUE
    
    POV_ClearBuffer();
}

void POV_ClearBuffer(void) {
    for(int s=0; s<POV_SLICES; s++) {
        for(int b=0; b<4; b++) display_buffer[s][b] = 0;
    }
}

// 홀 센서 인터럽트 핸들러 (RA7)
void POV_Sync_ISR(void) {
    static bool last_state = 1;
    if (PORTAbits.RA7 == 0 && last_state == 1) { // Falling edge
        pov_period = (uint16_t)TMR1H << 8 | TMR1L;
        TMR1H = 0; TMR1L = 0;
        
        // 다음 회전을 위한 슬라이스 간격 계산
        // slice_threshold = pov_period / POV_SLICES
        slice_threshold = pov_period / POV_SLICES;
        
        // Timer 2 (PR2)를 슬라이스 길이에 맞게 조정 (대략적인 값)
        // 8MHz/4 = 2Mhz. 1:1 Prescaler -> 0.5us per tick
        // 4375 ticks (4us) / 180 slices = 24.3 ticks per slice (4us)
        // PR2 = (slice_threshold * 8) / 4 ?? 복잡하니까 Timer 1 기준 분주 사용 권장
        
        current_slice = 0;
        pov_ready = true;
    }
    last_state = PORTAbits.RA7;
}

// 슬라이스 출력 인터럽트 (Timer 2 등)
void POV_Slice_ISR(void) {
    if (!pov_ready) return;
    
    // 현재 슬라이스 데이터 출력
    // D0-D7 (Port B)
    PORTB = display_buffer[current_slice][0];
    
    // D8-D12 (Port A 0-4)
    uint8_t d8_12 = display_buffer[current_slice][1] & 0x1F;
    PORTA = (PORTA & 0xE0) | d8_12;
    
    // Cathodes (Port C 5-7) - 예시로 항상 켬
    PORTCbits.RC5 = 1; 
    PORTCbits.RC6 = 1; 
    PORTCbits.RC7 = 1; 
    
    if (++current_slice >= POV_SLICES) {
        pov_ready = false; // 한 회전 끝
    }
}
