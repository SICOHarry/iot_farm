#include "veml.h"
#include "IIC.h"
#include "delay.h"

uint8_t veml7700_BUF[8]={0};
uint16_t dis_data;
float dis_temp;

void veml7700_init()
{
    I2C_SoftWare_Init(GPIOB, GPIO_PIN_9, GPIOB, GPIO_PIN_8, veml7700_I2C_NAME, 5);
	DelayUs(1);
}

void veml7700_write_cmd(uint8_t CMD, uint16_t config_info)
{
	I2C_SoftWare_Start(veml7700_I2C_NAME);
	I2C_SoftWare_SendByte(veml7700_I2C_NAME, veml7700_address_WR);
	I2C_SoftWare_SendByte(veml7700_I2C_NAME, CMD);
	I2C_SoftWare_SendByte(veml7700_I2C_NAME, config_info & 0xff);
	I2C_SoftWare_SendByte(veml7700_I2C_NAME, (config_info >> 8) & 0xff);
	I2C_SoftWare_Stop(veml7700_I2C_NAME);

}

void veml7700_Read_ALS_VAL(void)
{
	uint8_t i;
    I2C_SoftWare_Start(veml7700_I2C_NAME);
    I2C_SoftWare_SendByte(veml7700_I2C_NAME, veml7700_address_WR);
    I2C_SoftWare_SendByte(veml7700_I2C_NAME, 0x04);
	
    I2C_SoftWare_Start(veml7700_I2C_NAME); 
    I2C_SoftWare_SendByte(veml7700_I2C_NAME, veml7700_address_RD);
    for (i=0; i<3; i++)
    {   
        if (i == 3)
        {
            veml7700_BUF[i] = I2C_SoftWare_ReceiveByte(veml7700_I2C_NAME, 1);
        }
        else
        {
            veml7700_BUF[i] = I2C_SoftWare_ReceiveByte(veml7700_I2C_NAME, 1);
        }
    }
    I2C_SoftWare_Stop(veml7700_I2C_NAME);
    DelayUs(5);
}

uint8_t veml7700_task()
{
	static uint8_t ret = 0;
    static uint8_t cnt = 6;
    if(ret == 0)
    {
        ret = 1;
        if(cnt == 6)
        {
            veml7700_write_cmd(0x00, 0x1300);
            veml7700_write_cmd(0x03, 0x0000);
        }
    }
    else 
    {
        ret = 0;
        veml7700_Read_ALS_VAL();
        dis_data=veml7700_BUF[1];
        dis_data=(dis_data << 8) + veml7700_BUF[0];
        dis_temp = (float)((dis_data * 1152)/625);
        cnt++;
        if(cnt >= 5)
        {
            cnt = 0;
        }
    }
    return ret;
}
