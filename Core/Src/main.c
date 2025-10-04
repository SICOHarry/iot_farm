/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "IIC.h"
#include "Lora.h"
#include "delay.h"
#include "SHT30.h"
#include "VEML.h"
#include "Servo.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

extern int now_count;
extern float dis_temp;

int sht30_temp;               // 温度
uint16_t sht30_humi;          // 湿度
uint8_t sht30_read_status;    // SHT30读取状态

uint8_t Lora_test; // usart1接收
uint8_t RxBuffer[32]; // 接收缓冲区
uint8_t TxBuffer[37];  // 发送帧: 00 01 03 AA + 负载(最多32) + BB
uint16_t RxIndex = 0;   // 接收索引

bool RxCompleteFlag = 0; // 接收完成标志

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  // 打开sensor开关
  HAL_GPIO_WritePin(Sensor_switch_GPIO_Port, Sensor_switch_Pin, GPIO_PIN_SET);
  // 尝试initialize SHT30 sensor
  SHT30_Init();
  HAL_Delay(10);
  // 尝试initialize VEML7700 sensor
  veml7700_init();
  HAL_Delay(10);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {
    // 寻找iic温湿度设备SHT30
    now_count = I2C_FindIndex(SHT30_I2C_NAME);
    DelayS(1);
    sht30_read_status = SHT30_Read_Humiture(&sht30_temp, &sht30_humi); // 读取温湿度
    Set_Lora_name("Air_lab_node");


    Lora_SetMode(0, 0); // 传输模式
    HAL_UART_Receive_IT(&huart1, &Lora_test, 1);
    if (RxCompleteFlag == 1) {
      // 接收完成，发送数据
      TxBuffer[0] = 0x00;
      TxBuffer[1] = 0x01;
      TxBuffer[2] = 0x03;
      TxBuffer[3] = 0xAA;
      if (RxIndex > 32) RxIndex = 32;               // 保护（理论上不会超过）
      memcpy(&TxBuffer[4], RxBuffer, RxIndex);      // 复制负载
      TxBuffer[4 + RxIndex] = 0xBB;                 // 帧尾
      HAL_UART_Transmit_DMA(&huart1, TxBuffer, (uint16_t)((5 + RxIndex) <= sizeof(TxBuffer) ? (5 + RxIndex) : sizeof(TxBuffer)));
      RxCompleteFlag = 0;
    }

    // 寻找iic光照设备VEML7700
    now_count = I2C_FindIndex(veml7700_I2C_NAME);
    for (int i=0;i<=1;i++){
      veml7700_task();
      DelayS(1);
    }
    // 读取光照数据
    HAL_Delay(100);


    // 测试温湿度数据
    // if (sht30_read_status== 0) {
    //   // 读取成功
    //   HAL_Delay(100);
    //   HAL_UART_Transmit_DMA(&huart1, &sht30_temp, sizeof(sht30_temp));
    // }
    // else {
    //   // 读取失败
    //   HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"Error", 5);
    // }

    HAL_Delay(1000);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART1) {
    static uint8_t is_receiving = 0; // 0:等待帧头 1:接收中
    if (!is_receiving) {
      if (Lora_test == 0xAA) {       // 帧头
        is_receiving = 1;
        RxIndex = 0;                 // 重置写入索引
      }
    } else {
      if (Lora_test == 0xBB) {       // 帧尾
        RxCompleteFlag = 1;          // 一帧完成, 有效数据长度为 RxIndex
        is_receiving = 0;            // 回到等待帧头
      } else {
        if (RxIndex < sizeof(RxBuffer)) {
          RxBuffer[RxIndex++] = Lora_test; // 存入有效负载
        } else {
          // 溢出，丢弃本帧
          is_receiving = 0;
          RxIndex = 0;
        }
      }
    }
    HAL_UART_Receive_IT(&huart1, &Lora_test, 1);
  }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
