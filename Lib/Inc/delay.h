#ifndef _DELAY_H_
#define _DELAY_H_

#include "main.h"

/**
 * @brief Microsecond level delay.
 *
 * @param [us] Time to be delayed.
 */
static void DelayUs(unsigned int us)
{
    uint32_t startval, tickn, delays, wait;

    startval = SysTick->VAL;
    tickn = HAL_GetTick();
    //sysc = 64000;  //SystemCoreClock / (1000U / uwTickFreq);
    delays = us * 64 -1 ; // sysc / 1000 * udelay;

    if (delays >= startval) {
        while (HAL_GetTick() == tickn) {

        }
        wait = 64000 + startval - delays;
        while (wait < SysTick->VAL) {

        }
    }
    else {
        wait = startval - delays;
        while (wait < SysTick->VAL && HAL_GetTick() == tickn) {

        }
    }
}

/**
 * @brief Millisecond level delay.
 *
 * @param [ms] Time to be delayed.
 */
static void DelayMs(unsigned int ms)
{
    while (ms--) {
        DelayUs(1000);
    }
}

/**
 * @brief Second level delay.
 *
 * @param [s] Time to be delayed.
 */
static void DelayS(unsigned int s)
{
    while (s--) {
        DelayMs(1000);
    }
}

#endif /* _DELAY_H_ */
