/* 
 * File:   buzzer.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef BUZZER_H
#define	BUZZER_H

#include <xc.h>
#include <stdint.h>

void Buzzer_Init(void);
void Buzzer_Beep(uint16_t ms);
void Buzzer_Process(void); // 비동기 제어용

#endif	/* BUZZER_H */
