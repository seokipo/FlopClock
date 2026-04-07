#include "eeprom24.h"
#include "i2c.h"

void EEPROM24_Init(void) {
    I2C_Init();
}

bool EEPROM24_WriteByte(uint16_t addr, uint8_t data) {
    I2C_Start();
    I2C_Write(AT24C32_ADDR_W);
    I2C_Write((uint8_t)(addr >> 8));   // High Address (16-bit) 🕵️‍♂️✨
    I2C_Write((uint8_t)(addr & 0xFF)); // Low Address
    I2C_Write(data);
    I2C_Stop();
    
    // AT24C32 내부 쓰기 시간 대기 (약 5ms)
    __delay_ms(5); 
    return true;
}

uint8_t EEPROM24_ReadByte(uint16_t addr) {
    uint8_t data;
    I2C_Start();
    I2C_Write(AT24C32_ADDR_W);
    I2C_Write((uint8_t)(addr >> 8));
    I2C_Write((uint8_t)(addr & 0xFF));
    I2C_Restart();
    I2C_Write(AT24C32_ADDR_R);
    data = I2C_Read(0); // NACK for single read
    I2C_Stop();
    return data;
}

bool EEPROM24_WriteBuffer(uint16_t addr, uint8_t* data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {
        // 자기야! 페이지 경계를 넘을 때는 주의해야 해! 🕵️‍♂️✨
        // (간단하게 바이트 단위로 루프 돌릴게, 페이지 쓰기는 다음에 최적화하자!)
        if (!EEPROM24_WriteByte(addr + i, data[i])) return false;
    }
    return true;
}

bool EEPROM24_ReadBuffer(uint16_t addr, uint8_t* data, uint16_t len) {
    I2C_Start();
    I2C_Write(AT24C32_ADDR_W);
    I2C_Write((uint8_t)(addr >> 8));
    I2C_Write((uint8_t)(addr & 0xFF));
    I2C_Restart();
    I2C_Write(AT24C32_ADDR_R);
    
    for (uint16_t i = 0; i < len; i++) {
        data[i] = I2C_Read(i < (len - 1)); // Last byte gets NACK
    }
    I2C_Stop();
    return true;
}
