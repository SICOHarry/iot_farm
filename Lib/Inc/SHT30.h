#ifndef SHT30_H
#define SHT30_H

#include "stdbool.h"
#include "stdint.h"
#define SHT30_I2C_NAME "SHT30_I2C"
#define SHT30_ADDR (uint8_t)(0x44<<1)
#define SHT30_READ_HUMITURE (uint16_t)0x2c06
#define POLYNOMIAL 0x31
#define POLYNOMIAL_CXDZ 0x31

void SHT30_Init(void);
unsigned char SHT3X_CRC(uint8_t *data, uint8_t len);
void SHT30_CMD(uint16_t cmd);
uint8_t SHT30_Read_Humiture(int *temp, uint16_t *humi);

#endif
