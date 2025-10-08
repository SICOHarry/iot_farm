#ifndef __LORA_H
#define __LORA_H

#define LORA_REG_ADDR 0x00
#define LORA_UART_BAUD_REG 0x03

#define LORA_RX_BUFFER_SIZE 256

#include "stdio.h"
#include "stdint.h"
#include "string.h"
#include "stdlib.h"
#include "stdbool.h"

extern bool scan_flag;
extern bool scan_round;

typedef struct {
    char* key;
    float value;
} TelemetryData;

typedef struct {
    char* key;
    float value;
} GatewayConf;

void Set_Lora_name(const char *name);
void Lora_SetMode(bool M1, bool M0);
void Lora_WriteReg(uint8_t reg, uint8_t *data, uint8_t length);
void Lora_SetAddr(uint16_t addr);
HAL_StatusTypeDef Lora_ReadReg(uint8_t reg, uint8_t *data, uint8_t length);
HAL_StatusTypeDef Lora_Send_All(const char *cmd, const char *ack, uint8_t channel, uint32_t timeout_ms);
HAL_StatusTypeDef Lora_Send_Gateway(const char *cmd, const char *ack, uint32_t timeout_ms);
void Lora_Send_Telemetry(TelemetryData* data, int count);
_Bool Lora_Check_New_Message(char* buffer, int bufferSize);
void Lora_Handle_RPC(void);
//void Lora_GetConf(void);
HAL_StatusTypeDef Lora_GetConf_HAL(void);

#endif // !_LORA_H
