#include "i2c.h"

void I2C_Init(void) {
    TRISCbits.TRISC3 = 1; // SCL
    TRISCbits.TRISC4 = 1; // SDA
    
    SSPCON = 0x28;        // I2C Master mode, clock = Fosc/(4*(SSPADD+1))
    SSPSTAT = 0x80;       // Slew rate disabled for 100kHz
    SSPADD = 19;          // 100kHz @ 8MHz
}

void I2C_Wait(void) {
    while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
}

void I2C_Start(void) {
    I2C_Wait();
    SEN = 1;
}

void I2C_Restart(void) {
    I2C_Wait();
    RSEN = 1;
}

void I2C_Stop(void) {
    I2C_Wait();
    PEN = 1;
}

void I2C_Write(uint8_t data) {
    I2C_Wait();
    SSPBUF = data;
}

uint8_t I2C_Read(uint8_t ack) {
    uint8_t temp;
    I2C_Wait();
    RCEN = 1;
    I2C_Wait();
    temp = SSPBUF;
    I2C_Wait();
    ACKDT = (ack) ? 0 : 1;
    ACKEN = 1;
    return temp;
}
