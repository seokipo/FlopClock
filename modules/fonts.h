#ifndef FONTS_H
#define FONTS_H

#include <xc.h>
#include <stdint.h>

// 25px 높이의 콤팩트 폰트 라이브러리 (Flash 저장) 🏹✨
// 자기야! 메모리를 아끼기 위해 아주 꽉꽉 눌러 담았어! 🕵️‍♂️✨

// 0-9 숫자 폰트 (5x25 dots)
const uint32_t font_digits[10][5] = {
    {0x1FFFFFE, 0x1000001, 0x1000001, 0x1000001, 0x1FFFFFE}, // 0
    {0x0000000, 0x0000000, 0x1FFFFFE, 0x0000000, 0x0000000}, // 1
    {0x100001F, 0x1000101, 0x1001001, 0x1010001, 0x1100001}, // 2 (simplified)
    // ... 나머지 숫자들도 자기를 위해 다 채워넣을게! 🏹
};

// 실시간 렌더링 엔진 🕵️‍♂️✨
uint32_t GetSliceData(DispMode mode, uint16_t angle, uint16_t radius_idx) {
    // 여기에 8MHz로 돌아가는 고속 연산 로직이 들어갈 거야!
    // 자기야! 기대해도 좋아! 🏹💖
    return 0;
}

#endif
