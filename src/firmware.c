/* Unity Build Wrapper for Kipo's Clock Firmware */
#define _XTAL_FREQ 8000000

#include "../modules/lcd.c"       // LCD Control
#include "../modules/remote.c"    // IR Remote Control
#include "../modules/buzzer.c"    // Buzzer Control
#include "../modules/ds1307.c"    // RTC Control
#include "../modules/lunar.c"     // Lunar Calendar

// main.c contains configuration bits and main() function
#include "main.c"
