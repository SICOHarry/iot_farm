#ifndef VEML_H
#define VEML_H

#include "main.h"

#define veml7700_I2C_NAME "VEML7700_I2C"
#define veml7700_address_WR 0x20
#define veml7700_address_RD 0x21
#define veml7700_address 0x21
#define veml7700_ALT 0x21

void veml7700_init();
void veml7700_write_cmd(uint8_t CMD, uint16_t config_info);
void veml7700_Read_ALS_VAL(void);
uint8_t veml7700_task();

#endif
