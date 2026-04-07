#ifndef CONFIG_H
#define CONFIG_H

// FlopClock Hardware Configuration 🏹✨
// 자기야! 우리 시계의 물리적 제원을 이곳에 다 모아놨어! 🕵️‍♂️✨

#define _XTAL_FREQ 8000000          // 8MHz Internal OSC

// POV 물리 제원 (mm 단위)
#define INNER_DEAD_ZONE    32.85f   // 중앙 데드존 반지름 (mm)
#define OUTER_RADIUS       179.25f  // 외곽 LED까지의 반지름 (mm)
#define LED_PITCH          6.1f     // LED 간격 (mm)
#define TOTAL_LEDS         25       // 총 LED 개수 (12쌍 + 1개)

// POV 해상도 (Slices per rotation)
#define SLICE_COUNT        180      // 360도 중 2도당 1슬라이스
#define POINT_PIN          PORTAbits.RA7 // Hall Sensor (POINT) 🏹

// LED 포트 맵핑 (13 Ports)
// 12쌍의 병렬 LED (D0~D11) + 1개의 대형 LED (D12)
#define LED_PORT_L         PORTB    // D0~D7
#define LED_PORT_H         PORTA    // D8~D12 (RA0~RA4)

#endif
