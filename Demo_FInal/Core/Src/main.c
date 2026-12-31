/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "cmsis_os.h"
#include "cmsis_os2.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <kd88a_oled.h>
#include <kd88a.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <can_demo.h>
#include <sys/signal.h>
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
CAN_HandleTypeDef hcan;

I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_tx;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
int delta_ec11 = 0;
osThreadId_t OLED_DISPLAY_handle;
osThreadId_t KEY_CHECK_handle;
osThreadId_t OLED_TASK_handle;
osThreadId_t TEMPERATURE_GET_handle;
osThreadId_t MAIN_TASK_handle;
osThreadAttr_t OLED_ATTR = {.stack_size = 2048};
osMessageQueueId_t CAN_READ_DATA_QUEUE = NULL;
volatile uint8_t TTL_DATA_SWAP = 0;
volatile float temperature = 0;
volatile uint8_t countdown = 0;
volatile float can_read[5] = {0};
volatile int8_t line = 0;//用来指示oled函数现在光标指向哪一行
volatile uint8_t mode = 0;//用来指示该显示哪个菜单。0为主菜单，123为子菜单
volatile uint8_t lm75_mode = 0;//功能1的是否暂停依赖此。1停0继续。
PINPACK CFM = {
  GPIOA,
  GPIO_PIN_1
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_CAN_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART1_UART_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
void KEY_CHECK(void *pv);
void OLED_DISPLAY(void *pv);
void OLED_TASK(void *pv);
void TEMPERATURE_GET(void *pv);
void MAIN_TASK(void *pv);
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
  MX_CAN_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  CAN_READ_DATA_QUEUE = osMessageQueueNew(5, 4, NULL);
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  //OLED_DISPLAY_handle = osThreadNew(OLED_DISPLAY, NULL, &OLED_ATTR);
  KEY_CHECK_handle = osThreadNew(KEY_CHECK, NULL, NULL);
  OLED_TASK_handle = osThreadNew(OLED_TASK, NULL, &OLED_ATTR);
  TEMPERATURE_GET_handle = osThreadNew(TEMPERATURE_GET, NULL, NULL);
  MAIN_TASK_handle = osThreadNew(MAIN_TASK, NULL, NULL);


  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/**
  * @brief CAN Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 3;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_13TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = ENABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = DISABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN_Init 2 */

  /* USER CODE END CAN_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI1;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 15;
  if (HAL_TIM_Encoder_Init(&htim3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel4_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);

  /*Configure GPIO pins : PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PB4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void MAIN_TASK(void *pv){
  uint8_t can_data[8] = {0};
  CAN_START();
  for(;;){
    osDelay(100);
    if (mode == 4) {
      //写数据任务（发送）
      countdown = 5;
      can_data[0] = 0xFF;
      CAN_SEND(can_data); 
      for (int i = 0; i<5; i++) {
        float temp_temperature = temperature;
        memcpy(can_data, &temp_temperature, 4);
        CAN_SEND(can_data);    
        osDelay(1000);
        countdown--;  
      }
      mode = 128;
      
      osDelay(3000);
      mode = 2;
      line = 0;
    }else if(mode == 5){
        uint8_t can_data[8] = {0xAA};
        CAN_SEND(can_data);
      for (int i = 0; i<5; i++) {
        
        if(osMessageQueueGet(CAN_READ_DATA_QUEUE, &can_read[i], 0, 1500) != osOK){
          can_read[i] = 0xFFFF;
        }
        
        if (mode != 5) {
          for (int p = 0; p<5; p++) {
            can_read[p] = 0;
            
          }
          break;
        }


      }
      while(mode == 5){
        osDelay(10);
      }

    }else if(mode == 3){
      countdown = 10;
      
      for (int i = 0; i<10; i++) {
        uint8_t temperature_uart[4] = {0};
        memcpy(temperature_uart, &temperature, 4);
        HAL_UART_Transmit_DMA(&huart1, temperature_uart, 4);
        countdown--;
        osDelay(1000);
      }
      mode = 128;
      osDelay(3000);
      mode = 0;
      line = 0;
    }

  }
}
void OLED_TASK(void *pv){
  OLED_Init(&hi2c2);
  char oled_string[256];
  double oled_temperature = 0;
  for(;;){
    osDelay(20);
    if (lm75_mode == 0) {
    oled_temperature = temperature; 
    }
    if (mode == 0) {
      snprintf(oled_string, 256, 
        "main menu\n"
        "function 1\n"
        "function 2\n"
        "function 3\n"
        );
    }else if(mode == 1){
      snprintf(oled_string, 256, 
        "function 1  menu\n"
        "now:%.1f\n"
        "stop\n"
        "reset\n"
        "exit\n"
        ,oled_temperature);
    }else if(mode == 2){
      snprintf(oled_string, 256, 
        "function 2 menu\n"
        "data write\n"
        "data read\n"
        "exit\n"
        );
    }else if(mode == 3){
      snprintf(oled_string, 256, 
        "function 3 menu\n"
        "now:%.1f\n"
        "return after %ds\n"
        ,temperature,countdown);
    }else if(mode == 4){
      snprintf(oled_string, 256, 
        "data writing\n"
        "now: %.1f\n"
        "time:%d\n"
        ,temperature,countdown);
    }else if(mode == 5){
      snprintf(oled_string, 256, 
        "data reading\n"
        "%.1f\n"
        "%.1f\n"
        "%.1f\n"
        "%.1f\n"
        "%.1f\n"
        "exit\n"
        ,can_read[0],can_read[1],can_read[2],can_read[3],can_read[4]);
    }else if(mode == 128){
      SPECIAL_OLED();
      continue;
    }else{
      strcpy(oled_string, "ERROR!");
    }
    OLED_STR_QREFRESH(oled_string);
  }
}
void TEMPERATURE_GET(void *pv){
  uint8_t temperature_data[2];
  uint16_t raw;
  uint8_t neganum;
  /* Infinite loop */
  for(;;)
  { 
    osDelay(1000);
    HAL_I2C_Mem_Read(&hi2c1, 0x48<<1, 0x00, I2C_MEMADD_SIZE_8BIT, temperature_data, 2, 300);
    raw = temperature_data[1] + 256 * temperature_data[0];
    neganum = temperature_data[0]>>7;
    raw = raw << 1;
    raw = raw >> 8;
    temperature = raw * 0.5 - 128 * neganum;
  }
}
void KEY_CHECK(void *pv){
  HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
  int16_t last_ec11 = 0;
  int16_t new_ec11 = 0;
  uint8_t times_confirm = 0;
  for (; ; ) {
    osDelay(5);
    new_ec11 = -(__HAL_TIM_GET_COUNTER(&htim3));
    delta_ec11 = (int16_t)(new_ec11 - last_ec11 + delta_ec11);
    if (delta_ec11 > 1 || delta_ec11 < -1) {
      line += delta_ec11 / 2;
      delta_ec11 = delta_ec11 % 2;
    }
    if (line > 7) {
      line = line % 8;
    }else if(line < 0){
      line = (line % 8 + 8) % 8;
    }
    last_ec11 = new_ec11;
    //EC11编码器控制
    if (HAL_GPIO_ReadPin(CFM.GPION, CFM.PIN) == GPIO_PIN_RESET) {
    times_confirm++;
    }
    if (HAL_GPIO_ReadPin(CFM.GPION, CFM.PIN) == GPIO_PIN_SET) {
    times_confirm = 0;
    }
    if(times_confirm > 1){
      while (HAL_GPIO_ReadPin(CFM.GPION, CFM.PIN) == GPIO_PIN_RESET) {
      osDelay(20);
      }
      switch (mode) {
      case 0:
        switch (line) {
          case 1:
          mode = 1;
          line = 0;
          break;
          case 2:
          mode = 2;
          line = 0;
          break;
          case 3:
          mode = 3;
          line = 0;
          break;
        }
        break;
      case 1:
        switch (line) {
          case 2:
          lm75_mode = 1;
          
          break;
          case 3:
          lm75_mode = 0;
          break;
          case 4:
          mode = 0;
          line = 0;
          break;
        }
        break;
      case 2:
        switch(line){
          case 1:
          mode = 4;
          line = 0;
          break;
          case 2:
          mode = 5;

          line = 0;
          break;
          case 3:
          mode = 0;
          line = 0;
          break;
        }
        break;
      case 5:
      if (line == 6) {
        mode = 2;
        line = 0;
      }
      break;
      }
      
      times_confirm = 0;
    }
  }
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan){
  CAN_RxHeaderTypeDef Rxheader = {0};
  uint8_t data[8];
  float temperature_read = 0;
  if(hcan ->Instance == CAN1){
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &Rxheader, data);
    memcpy(&temperature_read, data, 4);
    osMessageQueuePut(CAN_READ_DATA_QUEUE, &temperature_read,0,0);
  }
}
/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM4 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM4)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
