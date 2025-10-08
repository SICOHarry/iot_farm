#ifndef SERVO_H
#define SERVO_H

#include "stdint.h"
#include "main.h"

void Servo_SetAngle(TIM_HandleTypeDef *htim, uint32_t Channel, float angle);

#endif // SERVO_H
