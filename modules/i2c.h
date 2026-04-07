/* 
 * File:   i2c.h
 * Author: Antigravity
 * Target: PIC16F886 (MSSP Module)
 */

#ifndef I2C_H
#define	I2C_H

#include <xc.h>
#include <stdint.h>

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Wait(void);
void I2C_Restart(void);
void I2C_Write(uint8_t data);
uint8_t I2C_Read(uint8_t ack);

#endif	/* I2C_H */
