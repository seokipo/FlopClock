#ifndef KEYSCAN_H
#define	KEYSCAN_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

// 키 핀 정의 (Active Low)
// RC5 = SW1 (DOWN), RC6 = SW2 (UP), RC7 = SW3 (SET)
#define KEY_DOWN PORTCbits.RC5
#define KEY_UP   PORTCbits.RC6
#define KEY_SET  PORTCbits.RC7

// 외부에서 참조할 전역 키 플래그
extern bool flag_key_down;
extern bool flag_key_up;
extern bool flag_key_set;
extern bool flag_key_set_long;

void Key_Init(void);
void Key_Scan(void);

#endif	/* KEYSCAN_H */
