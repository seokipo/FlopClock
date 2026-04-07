/* 
 * File:   pwm.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef PWM_H
#define	PWM_H

#include <xc.h>
#include <stdint.h>

void PWM_Init(void);
void PWM_SetFrequency(uint16_t freq);
void PWM_SetDuty(uint16_t duty_x10); // 800 for 80.0%
void PWM_Stop(void);

#endif	/* PWM_H */
