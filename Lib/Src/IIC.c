#include "IIC.h"
#include "string.h"
#include "delay.h"

I2C_DEVICE i2c_device;
int now_count;

unsigned char I2C_FindIndex(char* name)
{
    for (int i = 0; i < i2c_device.count; i++)
    {
        if (strcmp(i2c_device.name[i], name) == 0)
        {
            return i;
        }
    }
    return 255;
}

void SDA_H(char* name)
{
    HAL_GPIO_WritePin(i2c_device.I2C_SDA_PORT[now_count], i2c_device.I2C_SDA_PIN[now_count], GPIO_PIN_SET);
}

void SDA_L(char* name)
{
    HAL_GPIO_WritePin(i2c_device.I2C_SDA_PORT[now_count], i2c_device.I2C_SDA_PIN[now_count], GPIO_PIN_RESET);
}

void SCL_H(char* name)
{
    HAL_GPIO_WritePin(i2c_device.I2C_SCL_PORT[now_count], i2c_device.I2C_SCL_PIN[now_count], GPIO_PIN_SET);
}

void SCL_L(char* name)
{
    HAL_GPIO_WritePin(i2c_device.I2C_SCL_PORT[now_count], i2c_device.I2C_SCL_PIN[now_count], GPIO_PIN_RESET);
}

unsigned int SDA_R(char* name)
{
    return HAL_GPIO_ReadPin(i2c_device.I2C_SDA_PORT[now_count], i2c_device.I2C_SDA_PIN[now_count]);
}

void I2C_SoftWare_Init(GPIO_TypeDef* I2C_SCL_Port,
                       unsigned short I2C_SCL_Pin,
                       GPIO_TypeDef* I2C_SDA_Port,
                       unsigned short I2C_SDA_Pin,
                       char* I2C_Name,
                       unsigned int I2C_Speed)
{
    if (i2c_device.count >= I2C_NUM)
        return;

    i2c_device.name[i2c_device.count] = I2C_Name;
    i2c_device.I2C_SCL_PIN[i2c_device.count] = I2C_SCL_Pin;
    i2c_device.I2C_SCL_PORT[i2c_device.count] = I2C_SCL_Port;
    i2c_device.I2C_SDA_PIN[i2c_device.count] = I2C_SDA_Pin;
    i2c_device.I2C_SDA_PORT[i2c_device.count] = I2C_SDA_Port;
    i2c_device.I2C_SPEED[i2c_device.count] = I2C_Speed;
    i2c_device.count=i2c_device.count+1;
    SDA_H(I2C_Name);
    SCL_H(I2C_Name);
}

void I2C_SoftWare_Start(char* name)
{
    SCL_H(name);
    SDA_H(name);
    DelayUs(i2c_device.I2C_SPEED[now_count]);

    SDA_L(name);
    SCL_L(name);
}

void I2C_SoftWare_Stop(char* name)
{
	SDA_L(name);
    SCL_H(name);
    
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SDA_H(name);
}

bool I2C_SoftWare_WaitAck(char* name,
                           unsigned int TimeOut)
{
	SCL_L(name);
    SDA_H(name);
    
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SCL_H(name);
	DelayUs(i2c_device.I2C_SPEED[now_count]);
    while(SDA_R(name))
    {
//        if(--TimeOut == 0)
//        {
//            //I2C_SoftWare_Stop(name);

//            return 1;
//        }
        DelayUs(i2c_device.I2C_SPEED[now_count]);
    }
    SCL_L(name);
    return 0;
}

void I2C_SoftWare_Ack(char* name)
{
   // unsigned char count = I2C_FindIndex(name);

    SCL_L(name);
    SDA_L(name);
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SCL_H(name);
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SCL_L(name);
}

void I2C_SoftWare_NAck(char* name)
{
   // unsigned char count = I2C_FindIndex(name);

    SCL_L(name);
    SDA_H(name);
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SCL_H(name);
    DelayUs(i2c_device.I2C_SPEED[now_count]);
    SCL_L(name);
}

void I2C_SoftWare_SendByte(char* name,
                           unsigned char byte)
{
   // unsigned char count = I2C_FindIndex(name);
    unsigned char i = 0;
    for(;i<8;i++)
    {
		SCL_L(name); 
        if(byte & 0x80)
        {
            SDA_H(name);
        }
        else
        {
            SDA_L(name);
        }
        DelayUs(i2c_device.I2C_SPEED[now_count]);
        SCL_H(name);
        DelayUs(i2c_device.I2C_SPEED[now_count]);
        byte <<= 1;
    }
    SCL_L(name);
	DelayUs(i2c_device.I2C_SPEED[now_count]);
	I2C_SoftWare_WaitAck(name,2*i2c_device.I2C_SPEED[now_count]);
}

unsigned char I2C_SoftWare_ReceiveByte(char* name,
                                       unsigned char ack)
{
    //unsigned char count = I2C_FindIndex(name);
    unsigned char receive = 0;
    SDA_H(name);
    for(uint8_t i=0;i<8;i++)
    {
        SCL_L(name);
        DelayUs(i2c_device.I2C_SPEED[now_count]);
        SCL_H(name);
        receive = receive<<1;
		receive |= SDA_R(name);
        DelayUs(i2c_device.I2C_SPEED[now_count]);
    }
	SCL_L(name);
	DelayUs(i2c_device.I2C_SPEED[now_count]);
    if (!ack)
    {
        I2C_SoftWare_NAck(name);
    }
    else
    {
        I2C_SoftWare_Ack(name);
    }
    return receive;
}
