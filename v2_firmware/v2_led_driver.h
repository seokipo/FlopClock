/* 
 * FlopClock V2.0 'Next-Gen Brain' LED Driver (Zero-CPU) 🏗️🌠
 * Configurable Logic Cell (CLC) + MSSP (SPI) + Timer2 (PWM)
 */

#ifndef V2_LED_DRIVER_H
#define	V2_LED_DRIVER_H

#include <xc.h>

// --- HARDWARE ACCELERATED DRIVER INITIALIZATION 🕵️‍♂️🛡️ ---

void LED_Driver_Initialize(void) {
    // 1. Timer2 Setup (WS2812 Timing Pulse Creator) ⚡
    PR2 = 39;      // ~1.25us Bit Period @ 32MHz
    T2CON = 0x00;  // Pre:1:1
    TMR2 = 0;
    T2CLKCON = 0x01; // Fosc/4
    
    // 2. PWM6 Setup (Pulse Width Shaper) 🌊
    PWM6CON = 0x80; // Enabled
    PWM6DCH = 12;   // ~0.4us T0H (High Time) 📐
    PWM6DCL = 0;

    // 3. MSSP2 (SPI) Setup (Data Streamer) 🛰️🚀
    SSP2CON1 = 0x20; // Master mode, Fosc/4
    SSP2STAT = 0x40; // CKE:1
    SSP2ADD = 0;     // Max speed
    
    // 4. CLC1 Setup (The Master Logic Combiner) 🏗️🌠
    // SPI Data (SDO2) AND PWM (T0H Pattern)
    CLC1SEL0 = 0x1F; // SDO2 (SPI Data)
    CLC1SEL1 = 0x1E; // PWM6 OUT
    
    CLC1GLS0 = 0x02; // SDO2 True
    CLC1GLS1 = 0x08; // PWM6 True
    
    CLC1CON = 0x80;  // Basic AND-OR mode enabled 🕵️‍♂️✨🏹🛡️
    
    // Start Engine! 🚀
    T2CONbits.ON = 1;
}
// --- POV RENDER BUFFER (13 LEDs) 🛡️ ---
unsigned char spoke_buffer[39]; // 13 LEDs * 3 Bytes (G, R, B order for WS2812)

void LED_Clear_Spoke(void) {
    for(int i=0; i<39; i++) spoke_buffer[i] = 0;
}

void LED_Set_Pixel(unsigned char led_idx, unsigned char r, unsigned char g, unsigned char b) {
    if(led_idx >= 13) return;
    int base = led_idx * 3;
    spoke_buffer[base] = g;     // WS2812 Green First 🏹
    spoke_buffer[base + 1] = r; // Red
    spoke_buffer[base + 2] = b; // Blue
}

void LED_Show_Spoke(void) {
    LED_Show(spoke_buffer, 39);
}

// --- DATA TRANSMISSION 🛰️ ---

void LED_Show(unsigned char *data, int len) {
    for(int i=0; i<len; i++) {
        SSP2BUF = data[i]; // Just throw into Hardware! Zero CPU Shifting! 🕵️‍♂️✨
        while(!SSP2STATbits.BF); // Wait for Hardware Shift Done
    }
}

#endif	/* V2_LED_DRIVER_H */
