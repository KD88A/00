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
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <kd88a.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <usbd_cdc_if.h>
#include "CRCs.h"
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
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim6;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
osMutexId_t thread_mutex;
osMutexId_t uart1_mutex;
osThreadId_t UART1_OWNER_HANDLE = NULL;


PINPACK LED = {GPIOA,GPIO_PIN_6};
osThreadId_t task01_handle;
osThreadId_t task02_handle;
osThreadId_t task04_handle;
osThreadId_t task_change_handle;
osThreadId_t SG90_Control_handle;
//osThreadId_t USB_Receive_handle;
//osThreadId_t USB_Send_handle;
osSemaphoreId_t sema01;
osMessageQueueId_t msg01;
//osMessageQueueId_t USB_DATA_QUEUE;
//osMessageQueueId_t USB_NUM_QUEUE;
osMessageQueueId_t CONTENT_DATA_QUEUE;
osMessageQueueId_t CONTENT_LEN_QUEUE;
uint8_t rx1_count = 0;
uint8_t USB_MODE = 0;
uint8_t notfound[] = "NONE\n";
static uint8_t *max_loc = NULL;
static uint8_t max_len = 0;
volatile uint8_t content_data[64];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM6_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
void STR_SEND(uint8_t *str,uint8_t len);
static void task01(void *pv);
static void task02(void *pv);
static void task04(void *pv);
static void task_change(void *pv);
//void USB_Receive(void *contdata,void *contlen);
//void USB_Send(void *pv);
static void string_compare(uint8_t *pstr1, uint8_t *pstr2,
                           uint8_t len1, uint8_t len2,
                           uint8_t *max_len,uint8_t **max_loc);
static void SG90_Control(void *pv);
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
  MX_TIM3_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  thread_mutex = osMutexNew(NULL);
  uart1_mutex = osMutexNew(NULL);
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  msg01 = osMessageQueueNew(8, 2, NULL);
  //USB_DATA_QUEUE = osMessageQueueNew(512, 1, NULL);
  //USB_NUM_QUEUE = osMessageQueueNew(64, 1, NULL);
  CONTENT_DATA_QUEUE = osMessageQueueNew(512, 1, NULL);
  CONTENT_LEN_QUEUE = osMessageQueueNew(64, 1, NULL);
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  task01_handle = osThreadNew(task01, NULL, NULL);
  task02_handle = osThreadNew(task02, NULL, NULL);
  task04_handle = osThreadNew(task04, NULL, NULL);
  task_change_handle = osThreadNew(task_change, NULL, NULL);
  SG90_Control_handle = osThreadNew(SG90_Control, NULL, NULL);
  //USB_Receive_handle = osThreadNew(USB_Receive, NULL, NULL);
  //USB_Send_handle = osThreadNew(USB_Send, NULL, NULL);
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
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

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 71;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 20000;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 1500;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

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
  htim6.Init.Prescaler = 83;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 65535;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OnePulse_Init(&htim6, TIM_OPMODE_SINGLE) != HAL_OK)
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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);

  /*Configure GPIO pins : PE3 PE4 */
  GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : PA6 */
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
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
static void SG90_Control(void *pv){
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  uint16_t angle_pwm = 0;
  for (; ; ) {
  osMessageQueueGet(msg01, &angle_pwm, NULL, osWaitForever);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, angle_pwm);
  }
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  if(GPIO_Pin == GPIO_PIN_3){
    osThreadFlagsSet(task_change_handle, 1);
  }
}
void task_change(void *pv){
  uint8_t status = 0;
  osThreadSuspend(task01_handle);
  osThreadSuspend(task02_handle);
  osThreadSuspend(task04_handle);
  for(;;){
    uint8_t msg_task01[] = "switch to task01...\n";
    uint8_t msg_task02[] = "switch to task02...\n";
    uint8_t msg_task04[] = "switch to task04...\n";
    osThreadFlagsWait(1, osFlagsWaitAny, osWaitForever);
    osDelay(20);
    if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3) == GPIO_PIN_RESET){
      
      status++;
      if(status > 2)status = 0;
      switch (status) {
      case 0:osThreadSuspend(task04_handle);
      USB_MODE = 0;
      STR_SEND(msg_task01, sizeof msg_task01);
      osThreadResume(task01_handle);
      break;
      case 1:osThreadSuspend(task01_handle);
      USB_MODE = 1;
      STR_SEND(msg_task02, sizeof msg_task02);
      osThreadResume(task02_handle);
      break;
      case 2:osThreadSuspend(task02_handle);
      USB_MODE = 1;
      STR_SEND(msg_task04, sizeof msg_task04);
      osThreadResume(task04_handle);
      break;
      }
    }
  }
}
/*
void STR_SEND(uint8_t *str,uint8_t len){
  for (int i = 0; i< len; i++) {
  osMessageQueuePut(USB_DATA_QUEUE, &str[i], 0, osWaitForever);
  }
  osMessageQueuePut(USB_NUM_QUEUE, &len, 0, osWaitForever);
}
static void string_compare(uint8_t *pstr1, uint8_t *pstr2,
                           uint8_t len1, uint8_t len2,
                           uint8_t *max_len,  uint8_t **max_loc){
  
  uint8_t len = 0;
  *max_len = 0;
  *max_loc = NULL;
  for(uint8_t i = 0;i<len1;i++){
    for(uint8_t q = 0;q<len2;q++){
      if(*(pstr1 + i) == *(pstr2 + q) && (*(pstr1 + i) != 0)){
        uint8_t pmax;
        if(len1 - i > len2 - q){
          pmax = len2 - q;
        }else{
          pmax = len1 - i;
        }
        for(uint8_t p = 0;p < pmax;p++){
          if(*(pstr1 + i + p) == *(pstr2 + q + p) && (*(pstr1 + i) != 0)){
            len = p + 1;
          }else{
            break;
          }
        }
        if(len > *max_len){
          *max_len = len;
          *max_loc = pstr1 + i;
        }
      }
    }
  }
  if (*max_len == 0) {
  *max_loc = notfound;
  *max_len = sizeof(notfound);
  }
  
}
  */
void task01(void *pv){
  uint8_t order[3];
  for(;;){
    
    for(int i = 0;i<3;i++){
      osMessageQueueGet(CONTENT_DATA_QUEUE, &order[i], NULL, osWaitForever);
    }
    if(order[0] == 0xA5 && CRC08_Verify(order, 3) == 1){
      if(order[1] <=180 && order[1] >= 0){
        uint16_t pwm = order[1]*2000/180 + 500;
        osMessageQueuePut(msg01, &pwm, 0, osWaitForever);
        
        uint8_t reply[3];
        reply[0] = 0xA5;
        reply[1] = order[1];
        CRC08_Append(reply, 3);
        STR_SEND(reply, 3);
        
      }
    }
  }
}

void task02(void *pv){
  uint8_t frame1[33];
  uint8_t frame2[33];
  uint8_t reply[33];
  uint8_t rx1_count_1 = 0;
  uint8_t rx1_count_2 = 0;
  for(;;){
    
    
    osMessageQueueGet(CONTENT_LEN_QUEUE, &rx1_count_1, NULL, osWaitForever);
    
      for (int i = 0; i<rx1_count_1; i++) {
      osMessageQueueGet(CONTENT_DATA_QUEUE, &frame1[i], NULL, osWaitForever);
      }
      
      
      
        
        
        osMessageQueueGet(CONTENT_LEN_QUEUE, &rx1_count_2, NULL, osWaitForever);
        for (int i = 0; i<rx1_count_2; i++) {
        osMessageQueueGet(CONTENT_DATA_QUEUE, &frame2[i], NULL, osWaitForever);
        }
          
          
          
          if(frame1[rx1_count_1-1] != '\n' || frame2[rx1_count_2-1] != '\n')continue;
            string_compare(frame1,frame2,rx1_count_1-1,rx1_count_2-1,&max_len,&max_loc);

            
            for(int i = 0;i<max_len;i++){
              reply[i] = max_loc[i];
              reply[max_len] = (uint8_t)'\n';
            }
              
              STR_SEND(reply, max_len+1);
              
          
        
        
    

    
  } 
}

void task04(void *pv){
  
  uint8_t byte_num = 0;
  uint8_t content[64];
  for(;;){
    osDelay(100);//防止一上电再USB没有初始化时就发送
    uint8_t tmp_msg[] = "task04 ready\n";
    STR_SEND(tmp_msg,sizeof tmp_msg);
    osMessageQueueGet(CONTENT_LEN_QUEUE, &byte_num, NULL, osWaitForever);
    for(int i = 0;i<byte_num;i++){
      if(osMessageQueueGet(CONTENT_DATA_QUEUE, &content[i], NULL, 0) != osOK){
        Error_Handler();
      }
    }
    if(content[0] == 'S' && content[1] == 'T' && content[2] == 'A' && content[3] == 'R' && content[4] == 'T'){
      uint8_t earlyflag = 0;
      for(;;){
        earlyflag = 0;
        uint16_t time = 0;
        uint8_t key_pressed = 0;
        while(time<1000 || time>3000){
          time = rand();
        }
        for(uint16_t i = 0;i<time/20;i++){
          if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4) == GPIO_PIN_RESET){
            key_pressed++;
          }else{
            key_pressed = 0;
          }
          if (key_pressed > 1) {
          //提前按下
          uint8_t early[] = "EARLY\n";
          for (uint8_t i = 0; i<sizeof(early); i++) {
          osMessageQueuePut(USB_DATA_QUEUE, &early[i], 0, osWaitForever);
          }
          uint8_t length = sizeof(early);
          osMessageQueuePut(USB_NUM_QUEUE, &length, 0, osWaitForever);
          earlyflag = 1;
          break;
          }
          osDelay(20);
        }
        if(earlyflag == 1){
          
          break;
        }
        key_pressed = 0;
        uint32_t starttime = HAL_GetTick();;
        uint32_t finaltime = 0;
        for(;;){
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_RESET);
          
          if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4) == GPIO_PIN_RESET){
            key_pressed++;
          }else{
            key_pressed = 0;
          }
          if (key_pressed > 1){
            finaltime = HAL_GetTick();
            starttime = finaltime - starttime;
            uint8_t reply[13];
            //uint8_t time_str[5];
            snprintf(reply, sizeof reply, "TIME:%lums\n",starttime);
            //strcat(reply, time_str);
            //strcat(reply, "ms");
            
            for (uint8_t i = 0; i<sizeof(reply); i++) {
            osMessageQueuePut(USB_DATA_QUEUE, &reply[i], 0, osWaitForever);
            }
            uint8_t length = sizeof(reply);
            osMessageQueuePut(USB_NUM_QUEUE, &length, 0, osWaitForever);
            break;
          }
          osDelay(1);
        }
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_SET);
        osDelay(1000);
      }
    }
    
  }
}
/*
void USB_Receive(void *contdata){
  uint8_t length = 0;
  osMessageQueueGet(CONTENT_LEN_QUEUE, &length, NULL, osWaitForever);
  for(int i = 0;i < length;i++){
    if(osMessageQueueGet(CONTENT_DATA_QUEUE, *contdata[i], NULL, 0) != osOK){
      Error_Handler();
    }
  }
}
*/

/*
  USB发送函数：
  移植方法：初始化两个队列USB_NUM_QUEUE和USB_DATA_QUEUE
  使用注意事项：先传数据再传数据量（NUM）。否则会报错直接进错误处理。
*/
/*
void USB_Send(void *pv){
  uint8_t READY_TO_SEND[64];
  int i_MAX = 0;
  for(;;){
    
    osMessageQueueGet(USB_NUM_QUEUE, &i_MAX, NULL, osWaitForever);
    if(i_MAX > 64 || i_MAX < 1){
      Error_Handler();//超过单包最大长度64字节
    }
    
    
    for(int i = 0;i<i_MAX;i++){
      if(osMessageQueueGet(USB_DATA_QUEUE, &READY_TO_SEND[i], NULL, 0) != osOK){
        Error_Handler();//未能取出指定数量的数据
      }
      
    }
    CDC_Transmit_FS(READY_TO_SEND, i_MAX);
    osThreadFlagsWait(1, osFlagsWaitAny, osWaitForever);
  }
  return;
}
  */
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
  /* init code for USB_DEVICE */
  MX_USB_DEVICE_Init();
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
