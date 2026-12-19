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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <semphr.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct{
GPIO_TypeDef *GPION;
uint32_t PIN;
} PINPACK;//将pin打包处理，提高可移植性
#define K0case GPIO_PIN_4
#define K1case GPIO_PIN_3
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim6;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
PINPACK K0 = {GPIOE,GPIO_PIN_4};//任务切换按键
PINPACK K1 = {GPIOE,GPIO_PIN_3};//任务运行中按键
PINPACK LED1 = {GPIOA,GPIO_PIN_6};//对应LED
volatile uint8_t k0_flag = 0;//k0触发标志
volatile uint8_t k1_flag = 0;//k1触发标志
volatile uint8_t task_flag = 0;//当前正在运行的task，初始为0即不运行任何task
SemaphoreHandle_t task1_change_flag = NULL,task2_change_flag = NULL,task3_change_flag = NULL,task4_change_flag = NULL,task5_change_flag = NULL;//task切换标识
TaskHandle_t homework_1_handler = NULL,homework_2_handler = NULL,homework_3_handler = NULL,homework_4_handler = NULL,homework_5_handler = NULL;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM6_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
static void homework_1(void *pv);
static void homework_2(void *pv);
static void homework_3(void *pv);
static void homework_4(void *pv);
static void homework_5(void *pv);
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
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  task1_change_flag = xSemaphoreCreateCounting(1,0);
  task2_change_flag = xSemaphoreCreateCounting(1,0);
  task3_change_flag = xSemaphoreCreateCounting(1,0);
  task4_change_flag = xSemaphoreCreateCounting(1,0);
  task5_change_flag = xSemaphoreCreateCounting(1,0);
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  xTaskCreate(homework_1,"homework_1",128,NULL,15,&homework_1_handler);
  xTaskCreate(homework_2,"homework_2",128,NULL,15,&homework_2_handler);
  xTaskCreate(homework_3,"homework_3",128,NULL,15,&homework_3_handler);
  xTaskCreate(homework_4,"homework_4",128,NULL,15,&homework_4_handler);
  xTaskCreate(homework_5,"homework_5",128,NULL,15,&homework_5_handler);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 8399;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 199;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);

  /*Configure GPIO pins : PE3 PE4 */
  GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : PE5 */
  GPIO_InitStruct.Pin = GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA6 */
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI3_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI3_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void homework_1(void *pv){
  for(;;){
    if (xSemaphoreTake(task1_change_flag, portMAX_DELAY) == pdTRUE) {
      while(task_flag == 1){
        HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
        vTaskDelay(pdMS_TO_TICKS(499));
        
      }
      
    }
  }
}
void homework_2(void *pv){
  for(;;){
    if (xSemaphoreTake(task2_change_flag, portMAX_DELAY) == pdTRUE) {
      __HAL_TIM_SET_COUNTER(&htim6, 0);
      __HAL_TIM_SET_AUTORELOAD(&htim6, 4999);
      HAL_TIM_Base_Start_IT(&htim6);
      while (task_flag == 2) {
      
      }
      HAL_TIM_Base_Stop_IT(&htim6);
    }
  }
}void homework_3(void *pv){
  for(;;){
    if (xSemaphoreTake(task3_change_flag, portMAX_DELAY) == pdTRUE) {
      while(task_flag == 3){
        if(k1_flag == 1){
          k1_flag = 0;
          vTaskDelay(pdMS_TO_TICKS(19));
          if(HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET){
            HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
          }
        }
      }
      
    }
  }
}void homework_4(void *pv){
  for(;;){
    if (xSemaphoreTake(task4_change_flag, portMAX_DELAY) == pdTRUE) {
      while(task_flag == 4){
        if(k1_flag == 1){
          k1_flag = 0;
          uint8_t stopflag = 0;
          uint8_t times = 0;
          while(stopflag == 0){
            vTaskDelay(pdMS_TO_TICKS(19));
            if(HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET){
              times++;
            }else{
              stopflag = 1;
            }
          }
          
          if(0 < times && times < 50){
            HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
          }else if(times >= 50){
            uint8_t returnflag = 0,time = 0;
            times = 0;
            while(returnflag == 0){
              vTaskDelay(pdMS_TO_TICKS(19));
              time++;
              if(HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET){
                times++;
                
              }else{
                times = 0;
              }
              if(time == 5){
                HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
                time = 0;
              }
              if(times >= 50){
                returnflag = 1;
              }
              
            }
          }
        }
      }
      
    }
  }
}void homework_5(void *pv){
  for(;;){
    if (xSemaphoreTake(task5_change_flag, portMAX_DELAY) == pdTRUE) {
      
      while(task_flag == 5){
        if(k1_flag == 1){
          k1_flag = 0;
          vTaskDelay(pdMS_TO_TICKS(19));
          if(HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET){
            while (HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET) {
            vTaskDelay(pdMS_TO_TICKS(19));
            }
            TickType_t t1 = xTaskGetTickCount();
            while(xTaskGetTickCount() - t1 < pdMS_TO_TICKS(499)){
              
              if (HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET) {
              vTaskDelay(pdMS_TO_TICKS(19));
              if (HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET) {
              while (HAL_GPIO_ReadPin(K1.GPION, K1.PIN) == GPIO_PIN_RESET) {
              vTaskDelay(pdMS_TO_TICKS(19));
              }
              HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
              }
              
              }
              vTaskDelay(pdMS_TO_TICKS(19));
          }
        }
        
        }

      }
      
    }
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  BaseType_t woken = pdFALSE;

  switch(GPIO_Pin){
    case K0case:
    task_flag++;
    if (task_flag == 6) {
      task_flag = 1;
    }
    if (task_flag == 1) {
    xSemaphoreGiveFromISR(task1_change_flag, &woken);
    }else if (task_flag == 2) {
    xSemaphoreGiveFromISR(task2_change_flag, &woken);
    }else if (task_flag == 3) {
    xSemaphoreGiveFromISR(task3_change_flag, &woken);
    }else if (task_flag == 4) {
    xSemaphoreGiveFromISR(task4_change_flag, &woken);
    }else if (task_flag == 5) {
    xSemaphoreGiveFromISR(task5_change_flag, &woken);
    }
    break;
    case K1case:k1_flag = 1;
    break;
  }
  portYIELD_FROM_ISR(woken);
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
  * @note   This function is called  when TIM7 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
if (htim->Instance == TIM6) {
    HAL_GPIO_TogglePin(LED1.GPION, LED1.PIN);
  
  }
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
