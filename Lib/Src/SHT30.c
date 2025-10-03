#include "SHT30.h"
#include "IIC.h"
#include "delay.h"

void SHT30_Init(void)
{
    I2C_SoftWare_Init(GPIOA, GPIO_PIN_6, GPIOA, GPIO_PIN_7, SHT30_I2C_NAME, 6);
    HAL_Delay(10);
}

unsigned char SHT3X_CRC(uint8_t *data, uint8_t len)
{
	uint8_t bit;        
	uint8_t crc = 0xFF; 
	uint8_t byteCtr;    

	for(byteCtr = 0; byteCtr < len; byteCtr++) {
			crc ^= (data[byteCtr]);
			for(bit = 8; bit > 0; --bit) {
					if(crc & 0x80) {
							crc = (crc << 1) ^ POLYNOMIAL_CXDZ;
					}  else {
							crc = (crc << 1);
					}
			}
	}
	return crc;
}

void SHT30_CMD(uint16_t cmd)
{
	I2C_SoftWare_Start(SHT30_I2C_NAME);
    I2C_SoftWare_SendByte(SHT30_I2C_NAME, SHT30_ADDR + 0);

	I2C_SoftWare_SendByte(SHT30_I2C_NAME, (cmd >> 8) & 0xff); //MSB

	I2C_SoftWare_SendByte(SHT30_I2C_NAME, cmd & 0xff); //LSB

	I2C_SoftWare_Stop(SHT30_I2C_NAME);
	HAL_Delay(50);
}

uint8_t SHT30_Read_Humiture(int *temp, uint16_t *humi)
{
	uint8_t buff[6];
	
	SHT30_CMD(SHT30_READ_HUMITURE);
	
	I2C_SoftWare_Start(SHT30_I2C_NAME);
	I2C_SoftWare_SendByte(SHT30_I2C_NAME, SHT30_ADDR + 1);

	buff[0] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 1);
	buff[1] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 1);
	buff[2] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 1);
	buff[3] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 1);
	buff[4] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 1);
	buff[5] = I2C_SoftWare_ReceiveByte(SHT30_I2C_NAME, 0);
	I2C_SoftWare_Stop(SHT30_I2C_NAME);

	if(SHT3X_CRC(&buff[0], 2) == buff[2] && SHT3X_CRC(&buff[3], 2) == buff[5])
	{

		*temp = (-45 + (175.0 * ((buff[0] << 8) + buff[1]) / 65535.0));
		*humi = 100 * (((buff[3] << 8) + buff[4]) / 65535.0);
		if(*temp > 12500) *temp=12500;
		else if(*temp <- 4000) *temp=-4000;
		return 0;
	}
	else return 1;	
}
