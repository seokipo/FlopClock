#include <string.h>

void Storage_SaveDuty(uint16_t duty) {
    // 16비트 듀티값을 상위/하위 바이트로 나누어 저장
    eeprom_write(ADDR_DUTY_LOW, (uint8_t)(duty & 0xFF));
    eeprom_write(ADDR_DUTY_HIGH, (uint8_t)(duty >> 8));
}

uint16_t Storage_LoadDuty(void) {
    uint8_t lowByte = eeprom_read(ADDR_DUTY_LOW);
    uint8_t highByte = eeprom_read(ADDR_DUTY_HIGH);
    uint16_t duty = ((uint16_t)highByte << 8) | lowByte;
    
    // 유효성 검사 (0 ~ 1000 범위)
    if (duty > 1000) return 800; // 기본값 80.0%
    return duty;
}

bool Storage_SaveText(const char* text) {
    uint16_t len = strlen(text);
    if (len > 128) len = 128; // 마스터 텍스트 최대 128자 제한 🏹
    return EEPROM24_WriteBuffer(ADDR_EXT_TEXT_START, (uint8_t*)text, len + 1);
}

void Storage_LoadText(char* buf, uint8_t max_len) {
    EEPROM24_ReadBuffer(ADDR_EXT_TEXT_START, (uint8_t*)buf, max_len);
}
