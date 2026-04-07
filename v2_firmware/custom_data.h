// --- FlopClock Master v3.2.6 (K-Spirit Edition) 🇰🇷🛡️✨ ---
// 🕵️‍♂️ 자기야! 이 파일은 GUI(FlopClockManager)에서 자동으로 생성되는 설정 파일이야!

#ifndef CUSTOM_DATA_H
#define CUSTOM_DATA_H

#include <stdint.h>

const char POV_TEXT[] = "FLOPCLOCK K-SPIRIT";
const char POV_MODE[] = "analog";

// --- Color Palette (RGB888) 🎨 ---
const uint32_t COL_TEXT = 0xFFFFFF; // White
const uint32_t COL_DATE = 0x10B981; // Green
const uint32_t COL_TIME = 0xA855F7; // Purple
const uint32_t COL_HOUR = 0x3B82F6; // Blue
const uint32_t COL_MIN  = 0x3B82F6; // Blue
const uint32_t COL_SEC  = 0xEF4444; // Red
const uint32_t COL_DOTS = 0xFFFFFF; // White
const uint32_t COL_BAR  = 0x64FFDA; // Cyan
const uint32_t COL_MARKER = 0x475569; // Gray

// --- Options 🕵️‍♂️🔘 ---
const int SHOW_ANALOG_DATE = 1; // 1: ON, 0: OFF (V3.2.6 Upgrade!)

#endif /* CUSTOM_DATA_H */
