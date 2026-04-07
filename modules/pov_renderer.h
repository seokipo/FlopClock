#ifndef POV_RENDERER_H
#define POV_RENDERER_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "config.h"

// POV 렌더링을 위한 핵심 함수들 🏹✨
void POV_ClearBuffer(void);
void POV_RenderAnalog(uint8_t h, uint8_t m, uint8_t s);
void POV_RenderText(const char* txt);
void POV_RenderDigital(uint8_t h, uint8_t m, uint8_t s, uint8_t mon, uint8_t day);

#endif
