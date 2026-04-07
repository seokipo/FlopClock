/* 
 * File:   remote.h
 * Author: Antigravity
 * Target: PIC16F886
 * Created: 2026-02-10
 */

#ifndef REMOTE_H
#define	REMOTE_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

void Remote_Init(void);
bool Remote_GetCommand(uint8_t *cmd);
bool Remote_GetCommandExt(uint8_t *cmd, bool *is_repeat); // 자기야! 리피트인지 알려주는 새 함수야!
bool Remote_GetRaw(uint32_t *raw_data);
bool Remote_IsSignalActive(void);
void Remote_ResetStatus(void); // 리모컨 상태 초기화
void Remote_Process(void); // 타이머 캡처 인터럽트 또는 폴링에서 호출
void Remote_Tick_1ms(void); // 1ms 마다 호출하여 내부 카운터 갱신

#endif	/* REMOTE_H */
