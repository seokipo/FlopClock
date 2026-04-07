#include "adc.h"

void ADC_Init(void) {
    // RA1(AN1), RA2(AN2)를 아날로그 입력으로 설정
    TRISA |= 0x06;  // RA1, RA2 Input
    ANSEL |= 0x06;  // AN1, AN2 Analog
    
    // ADCON1: ADFM=1(Right justified), VCFG1=0(Vss), VCFG0=0(Vdd)
    ADCON1 = 0x80;
    
    // ADCON0: ADCS=01(Fosc/8), CHS=0000(AN0 initial), ADON=1
    ADCON0 = 0x41; 
}

uint16_t ADC_Read(uint8_t channel) {
    ADCON0 &= 0xC3;     // Channel bits Clear
    ADCON0 |= (channel << 2); // Channel Select
    
    __delay_us(20);     // Acquisition time
    GO_nDONE = 1;       // Start conversion
    
    while(GO_nDONE);    // Wait for conversion to complete
    
    return ((uint16_t)ADRESH << 8) | ADRESL;
}

uint8_t ADC_Get8Bit(uint8_t channel) {
    uint16_t val = ADC_Read(channel);
    // 10비트(0-1023)를 8비트(0-255)로 변환
    return (uint8_t)(val >> 2);
}
