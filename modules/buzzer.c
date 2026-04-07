#include "buzzer.h"

static uint16_t buzz_timer = 0;

void Buzzer_Init(void) {
    TRISAbits.TRISA3 = 0; // RA3 Output
    PORTAbits.RA3 = 0;
}

void Buzzer_Beep(uint16_t ms) {
    uint8_t gie_save = GIE;
    GIE = 0; 
    buzz_timer = ms; 
    GIE = gie_save;
    
    if (ms > 0) PORTAbits.RA3 = 1; // 부저 ON
    else PORTAbits.RA3 = 0;        // 0이면 즉시 OFF
}

void Buzzer_Process(void) {
    if (buzz_timer > 0) {
        buzz_timer--;
        if (buzz_timer == 0) {
            PORTAbits.RA3 = 0; // 시간 다 되면 부저 OFF
        }
    }
}

void Buzzer_On(void) {
     PORTAbits.RA3 = 1;
}

void Buzzer_Off(void) {
     PORTAbits.RA3 = 0;
}
