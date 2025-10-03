/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Sensor_switch_Pin GPIO_PIN_5
#define Sensor_switch_GPIO_Port GPIOA
#define SHT30_SCL_Pin GPIO_PIN_6
#define SHT30_SCL_GPIO_Port GPIOA
#define SHT30_SDA_Pin GPIO_PIN_7
#define SHT30_SDA_GPIO_Port GPIOA
#define Lora_M0_Pin GPIO_PIN_14
#define Lora_M0_GPIO_Port GPIOB
#define Lora_M1_Pin GPIO_PIN_15
#define Lora_M1_GPIO_Port GPIOB
#define PWM1_Pin GPIO_PIN_8
#define PWM1_GPIO_Port GPIOA
#define Lora_TX_Pin GPIO_PIN_9
#define Lora_TX_GPIO_Port GPIOA
#define Lora_RX_Pin GPIO_PIN_10
#define Lora_RX_GPIO_Port GPIOA
#define PWM2_Pin GPIO_PIN_11
#define PWM2_GPIO_Port GPIOA
#define PWM3_Pin GPIO_PIN_7
#define PWM3_GPIO_Port GPIOB
#define VEML_SDA_Pin GPIO_PIN_8
#define VEML_SDA_GPIO_Port GPIOB
#define VEML_SCL_Pin GPIO_PIN_9
#define VEML_SCL_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
