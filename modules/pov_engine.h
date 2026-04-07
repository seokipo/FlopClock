#ifndef POV_ENGINE_H
#define POV_ENGINE_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

// POV 설정
#define POV_SLICES 180           // 360도 중 180구간 (2도 해상도)
#define LED_COUNT 25             // 25개 LED

// 핀 맵 정의 (회로도 기반)
// Anodes: RB0-RB7 (D0-D7), RA0-RA4 (D8-D12)
// Cathodes: RC5 (RED), RC6 (GREEN), RC7 (BLUE)
// Sync: RA7 (POINT - Hall Sensor)

void POV_Init(void);
void POV_Process(void);          // 메인 루프에서 호출
void POV_Sync_ISR(void);         // RA7 홀 센서 인터럽트 발생 시 호출
void POV_Slice_ISR(void);        // Timer 2 슬라이스 타이밍 인터럽트 시 호출

// 디스플레이 데이터 설정
void POV_SetPixel(uint8_t slice, uint8_t led, uint8_t color_mask);
void POV_ClearBuffer(void);

#endif // POV_ENGINE_H
