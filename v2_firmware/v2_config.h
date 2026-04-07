/* 
 * FlopClock V2.0 'Next-Gen Brain' Configuration 🛰️🚀🌌
 * Target: PIC16F18855 @ 32MHz Internal OSC
 * Designer: Antigravity x USER (Master)
 */

#ifndef V2_CONFIG_H
#define	V2_CONFIG_H

#include <xc.h>

// --- CONFIGURATION WORDS (PIC16F18855 Specialized) 🕵️‍♂️🛡️ ---

// CONFIG1
#pragma config FEXTOSC = OFF    // External Oscillator not used
#pragma config RSTOSC = HFINT32 // Power-up default: 32MHz Internal OSC ⚡
#pragma config CLKOUTEN = OFF   // Clock Out disabled
#pragma config CSWEN = ON       // Clock Switch Enable
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor

// CONFIG2
#pragma config MCLRE = ON       // MCLR pin is Master Clear
#pragma config PWRTE = ON       // Power-up Timer enabled
#pragma config LPBOREN = OFF    // Low-Power BOR disabled
#pragma config BOREN = ON       // Brown-out Reset enabled
#pragma config BORV = LO        // Brown-out Reset Voltage low
#pragma config ZCD = OFF        // Zero-cross detect disabled
#pragma config PPS1WAY = OFF    // PPS can be reconfigured 🎨📐
#pragma config STVREN = ON      // Stack Overflow/Underflow Reset

// CONFIG3
#pragma config WDTCPS = WDTCPS_31 // WDT period 1:65536
#pragma config WDTE = OFF       // WDT disabled
#pragma config WDTCWS = WDTCWS_7 // WDT window always open
#pragma config WDTCCS = SC      // WDT clock from SOSC

// CONFIG4
#pragma config WRT = OFF        // Flash Write Protection disabled
#pragma config SCANE = available // Scanner available
#pragma config LVP = ON         // Low Voltage Programming enabled 🚀

// CONFIG5
#pragma config CP = OFF         // User Memory Code Protection disabled
#pragma config CPD = OFF        // Data Memory Code Protection disabled

// --- SYSTEM INITIALIZATION 🕵️‍♂️✨ ---

void SYSTEM_Initialize(void) {
    // 32 MHz HFINTOSC Setup ⚡🚀
    OSCCON1 = 0x60; // NOSC = HFINTOSC (110)
    OSCCON3 = 0x00; 
    OSCFRQ  = 0x06; // HFFRQ = 32MHz (110)
    
    // PORT Initial States
    LATA = 0; LATB = 0; LATC = 0;
    TRISA = 0xFF; TRISB = 0xFF; TRISC = 0xFF; // All Inputs initially
    ANSELA = 0; ANSELB = 0; ANSELC = 0;       // All Digital 🕵️‍♂️🏹🛡️
}

#endif	/* V2_CONFIG_H */
