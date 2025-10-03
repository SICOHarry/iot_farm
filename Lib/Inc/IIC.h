#ifndef __IIC_H
#define __IIC_H

#define I2C_NUM 2

#include "main.h"
#include "stdbool.h"

typedef struct {
    char* name[I2C_NUM];
    GPIO_TypeDef* I2C_SCL_PORT[I2C_NUM];
    unsigned short I2C_SCL_PIN[I2C_NUM];
    GPIO_TypeDef* I2C_SDA_PORT[I2C_NUM];
    unsigned short I2C_SDA_PIN[I2C_NUM];
    unsigned int I2C_SPEED[I2C_NUM];
    unsigned char count; 
} I2C_DEVICE;

unsigned char I2C_FindIndex(char* name);
void SDA_H(char* name);
void SCL_H(char* name);
void SDA_L(char* name);
void SCL_L(char* name);
unsigned int SDA_R(char* name);

void I2C_SoftWare_Init(GPIO_TypeDef* I2C_SCL_Port,
                       unsigned short I2C_SCL_Pin,
                       GPIO_TypeDef* I2C_SDA_Port,
                       unsigned short I2C_SDA_Pin,
                       char* I2C_Name,
                       unsigned int I2C_Speed);

void I2C_SoftWare_Start(char* name);

void I2C_SoftWare_Stop(char* name);

bool I2C_SoftWare_WaitAck(char* name,
                           unsigned int TimeOut);

void I2C_SoftWare_Ack(char* name);

void I2C_SoftWare_NAck(char* name);

void I2C_SoftWare_SendByte(char* name,
                           unsigned char byte);

unsigned char I2C_SoftWare_ReceiveByte(char* name,
                                       unsigned char ack);

#endif
