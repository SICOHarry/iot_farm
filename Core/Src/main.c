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
#include "cJSON.h"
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

uint8_t Lora_conf[1] = {0};
uint8_t Lora_test; // usart1接收
uint8_t RxBuffer[256]; // 接收缓冲区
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

  // 初始化Lora
  Set_Lora_name("Air_lab_node");
  Lora_SetMode(0, 0); // 传输模式
  HAL_UART_Receive_IT(&huart1, &Lora_test, 1); // 使能中断接收

  // servo enable
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {


    // if (RxCompleteFlag == 1) {
    //   // 接收完成，发送数据
    //   TxBuffer[0] = 0x00;
    //   TxBuffer[1] = 0x01;
    //   TxBuffer[2] = 0x03;
    //   TxBuffer[3] = 0xAA;
    //   if (RxIndex > 32) RxIndex = 32;               // 保护（理论上不会超过）
    //   memcpy(&TxBuffer[4], RxBuffer, RxIndex);      // 复制负载
    //   TxBuffer[4 + RxIndex] = 0xBB;                 // 帧尾
    //   HAL_UART_Transmit_DMA(&huart1, TxBuffer, (uint16_t)((5 + RxIndex) <= sizeof(TxBuffer) ? (5 + RxIndex) : sizeof(TxBuffer)));
    //   RxCompleteFlag = 0;
    // }

    // 寻找iic温湿度设备SHT30
    now_count = I2C_FindIndex(SHT30_I2C_NAME);
    HAL_Delay(1000);
    sht30_read_status = SHT30_Read_Humiture(&sht30_temp, &sht30_humi); // 读取温湿度

    // 寻找iic光照设备VEML7700
    now_count = I2C_FindIndex(veml7700_I2C_NAME);
    for (int i=0;i<=1;i++){
      veml7700_task();  // 读取光照
      HAL_Delay(1000);
    }
    HAL_Delay(100);
    //
    //
    // 发送数据
    TelemetryData data1[] = {
      {"Illumination", dis_temp},
      {"Temperature", sht30_temp},
      {"Humidity", sht30_humi},
    };
    int count = sizeof(data1) / sizeof(data1[0]);
    Lora_Send_Telemetry(data1, count);
    HAL_Delay(2000);

    // 数据接收
    // 检查是否接收到一帧完整的JSON数据
    if (RxCompleteFlag == 1) {
      cJSON *root = NULL;
      root = cJSON_Parse((char*)RxBuffer); // 将接收缓冲区的内容解析为cJSON对象

      if (root != NULL) {
        // 解析成功！🎉
        // // 1. 提取 "name" (字符串类型)
        // cJSON *name_item = cJSON_GetObjectItem(root, "name");
        // if (cJSON_IsString(name_item)) {
        //   char command_str[32];
        //   strcpy(command_str, name_item->valuestring);
        //   // 在这里你可以根据 command_str 的内容执行不同操作
        //   // 例如: if (strcmp(command_str, "set_servo") == 0) { ... }
        // }
        //
        // // 2. 提取 "ID" (数字类型)
        // cJSON *ID_item = cJSON_GetObjectItem(root, "ID");
        // if (cJSON_IsNumber(ID_item)) {
        //   int ID_item = ID_item->valueint;
        // }

        // 3. 提找到名为 "params" 的子对象
        cJSON *params_obj = cJSON_GetObjectItem(root, "params");
        // 如果存在
        if (cJSON_IsObject(params_obj)) {
          cJSON *servo_angle_item = cJSON_GetObjectItem(params_obj, "servo_angle");
          if (cJSON_IsNumber(servo_angle_item)) {
            uint8_t servo_angle = servo_angle_item->valueint;
            // TODO: 使用 servo_angle
            Servo_SetAngle(&htim1, TIM_CHANNEL_1, servo_angle); // 设置舵机角度
            HAL_Delay(10);
          }
        }
        // 可以在这里打印解析结果进行调试
        // printf("Parsed command: %s, angle: %d\r\n", command_str, servo_angle);

      } else {
        // 解析失败，可以打印错误信息
        // printf("cJSON_Parse error: %s\r\n", cJSON_GetErrorPtr());
      }

      // !! 关键步骤：释放cJSON对象占用的内存，防止内存泄漏 !!
      if (root != NULL) {
        cJSON_Delete(root);
      }

      // 处理完毕，重置标志位和缓冲区
      RxCompleteFlag = 0;
      RxIndex = 0;
      memset(RxBuffer, 0, sizeof(RxBuffer));
    }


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

    // HAL_Delay(1000);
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
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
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
// 使用静态变量来跟踪JSON接收状态，它们的值在中断调用之间会保持
static int brace_count = 0;      // 用于记录花括号的嵌套层级
static bool is_receiving = false; // 标志位，判断是否已开始接收JSON
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART1) {
    // // 测试使用
    // static uint8_t is_receiving = 0; // 0:等待帧头 1:接收中
    // if (!is_receiving) {
    //   if (Lora_test == 0xAA) {       // 帧头
    //     is_receiving = 1;
    //     RxIndex = 0;                 // 重置写入索引
    //   }
    // } else {
    //   if (Lora_test == 0xBB) {       // 帧尾
    //     RxCompleteFlag = 1;          // 一帧完成, 有效数据长度为 RxIndex
    //     is_receiving = 0;            // 回到等待帧头
    //   } else {
    //     if (RxIndex < sizeof(RxBuffer)) {
    //       RxBuffer[RxIndex++] = Lora_test; // 存入有效负载
    //     } else {
    //       // 溢出，丢弃本帧
    //       is_receiving = 0;
    //       RxIndex = 0;
    //     }
    //   }
    // }

    // 1. 检查缓冲区是否会溢出
    if (RxIndex >= sizeof(RxBuffer) - 1) {
      // 缓冲区满了，但JSON还没接收完，说明出错了或消息太长
      // 重置所有状态，丢弃这一帧数据
      RxIndex = 0;
      brace_count = 0;
      is_receiving = false;
      memset(RxBuffer, 0, sizeof(RxBuffer));
      // 重新使能中断并返回
      HAL_UART_Receive_IT(&huart1, &Lora_test, 1);
      return;
    }

    // 2. 将接收到的字节存入缓冲区
    RxBuffer[RxIndex++] = Lora_test;

    // 3. 实现括号层级计数逻辑
    // 如果还没开始接收，并且当前字节是 '{'，则标记开始
    if (!is_receiving && Lora_test == '{') {
      is_receiving = true;
      brace_count = 1;
    }
    // 如果已经开始了，就继续计数
    else if (is_receiving) {
      if (Lora_test == '{') {
        brace_count++;
      } else if (Lora_test == '}') {
        brace_count--;
      }
    }

    // 4. 检查JSON是否接收完整
    // 当 brace_count 从 1 变为 0 时，说明最外层的 {} 已经配对
    if (is_receiving && brace_count == 0) {
      RxBuffer[RxIndex] = '\0'; // 添加字符串结束符
      RxCompleteFlag = 1;       // 设置接收完成标志

      // 重置状态，为下一条消息做准备
      is_receiving = false;
      // 注意：RxIndex 留给主循环处理完数据后再清零
    }

    // 重新使能中断，准备接收下一个字节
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
