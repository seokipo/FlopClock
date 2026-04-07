/* 
 * File:   adc.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef ADC_H
#define	ADC_H

#include <xc.h>
#include <stdint.h>

void ADC_Init(void);
uint16_t ADC_Read(uint8_t channel);
uint8_t ADC_Get8Bit(uint8_t channel);

#endif	/* ADC_H */
