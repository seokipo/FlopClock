/* 
 * File:   eeprom24.h
 * Author: Antigravity
 * Target: AT24C32N (External I2C EEPROM - 32Kbit)
 */

#ifndef EEPROM24_H
#define	EEPROM24_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

#define AT24C32_ADDR_W  0xA0
#define AT24C32_ADDR_R  0xA1

void EEPROM24_Init(void);
bool EEPROM24_WriteByte(uint16_t addr, uint8_t data);
uint8_t EEPROM24_ReadByte(uint16_t addr);
bool EEPROM24_WriteBuffer(uint16_t addr, uint8_t* data, uint16_t len);
bool EEPROM24_ReadBuffer(uint16_t addr, uint8_t* data, uint16_t len);

#endif	/* EEPROM24_H */
