/* 
 * FlopClock V2.0 'Next-Gen Brain' PPS Configuration 🎨📐
 * Peripheral Pin Select (PPS) - Remapping digital signals
 */

#ifndef V2_PPS_H
#define	V2_PPS_H

#include <xc.h>

void PPS_Initialize(void) {
    // 1. PIN Unlock Sequence 🕵️‍♂️🛡️
    PPSLOCK = 0x55;
    PPSLOCK = 0xAA;
    PPSLOCKbits.PPSLOCKED = 0x00; // Unlock PPS

    // --- I2C (MSSP1) Mapping: RTC 통신용 🎨 ---
    // RB1 = SCL1, RB2 = SDA1 (자기가 원하면 바꿀 수 있어! 🕵️‍♂️✨)
    SSP1CLKPPS = 0x09; // RB1 -> MSSP1 SCL Input
    RB1PPS = 0x14;     // MSSP1 SCL -> RB1 Output
    
    SSP1DATPPS = 0x0A; // RB2 -> MSSP1 SDA Input
    RB2PPS = 0x15;     // MSSP1 SDA -> RB2 Output

    // --- LED Signal Mapping: CLC Output 🏗️🌠 ---
    // RA0 = CLC1 OUT (WS2812 DIN용) 🏹🛡️
    RA0PPS = 0x01;     // CLC1OUT -> RA0 Output

    // --- UART (DEBUG) Mapping 🕵️‍♂️ ---
    // RC6 = TX, RC7 = RX
    RC6PPS = 0x10;     // EUSART TX -> RC6
    RXPPS = 0x17;      // RC7 -> EUSART RX

    // --- Auxiliary Peripherals Mapping (RC1: Temp, RC2: Buzzer) 🌡️🔔 ---
    // RC1: DS18B20 (Digital I/O - No PPS needed for Bit-Banging, but Pin Setup required)
    // RC2: CCP1 PWM (Buzzer) 🏹
    RC2PPS = 0x09;     // CCP1 OUT -> RC2 Output

    // 2. PIN Lock Sequence 🛡️
    PPSLOCK = 0x55;
    PPSLOCK = 0xAA;
    PPSLOCKbits.PPSLOCKED = 0x01; // Lock PPS
}

#endif	/* V2_PPS_H */
