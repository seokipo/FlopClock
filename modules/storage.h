/* 
 * File:   storage.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-12
 */

#ifndef STORAGE_H
#define	STORAGE_H

#include <xc.h>
#include <stdint.h>

#include "eeprom24.h"

// [내부 EEPROM (256B)]
#define ADDR_DUTY_LOW       0x00
#define ADDR_DUTY_HIGH      0x01
#define ADDR_VER_PATCH      0x02

// [외부 EEPROM (AT24C32, 4KB)] 🕵️‍♂️✨
// 폰트나 긴 텍스트 등 대용량 데이터를 여기서 관리해!
#define ADDR_EXT_TEXT_START 0x0000 
#define ADDR_EXT_COL_START  0x0100

void Storage_SaveDuty(uint16_t duty);
uint16_t Storage_LoadDuty(void);

// 외부 저장공간 인터페이스 🏹
bool Storage_SaveText(const char* text);
void Storage_LoadText(char* buf, uint8_t max_len);

#endif	/* STORAGE_H */
