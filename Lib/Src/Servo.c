#include "Servo.h"

void Servo_SetAngle(TIM_HandleTypeDef *htim, uint32_t Channel, uint8_t angle) {
    if (angle > 180) {
        angle = 180; // 限制最大角度为180度
    }
    // 计算对应的脉宽值，假设0度对应1ms，180度对应2ms
    uint16_t pulse = (uint16_t)(50 + (angle * 198 / 180)); // 脉宽范围: 50 - 248
    __HAL_TIM_SET_COMPARE(htim, Channel, pulse);
}