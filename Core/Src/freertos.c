/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "queue.h"

#include "led_driver.h"
#include "color_led_driver.h"
#include "beep_driver.h"
#include "ldr_driver.h"
#include "uart_driver.h"
#include "string.h"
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
/* USER CODE BEGIN Variables */

TaskHandle_t LED_TaskHandle;
TaskHandle_t Color_led_TaskHandle;
TaskHandle_t keydelete_TaskHandle;
TaskHandle_t uart_task_handle;

QueueHandle_t colorQueue;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

void LED_Task(void *argument);

void Color_led_Task(void *argument);

void beepandLdr_on_Task(void *argument);

void keydelete_Task(void *argument);

void uart_task(void *argument);

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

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
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */

  xTaskCreate(LED_Task, "LED_Task", 128, NULL, osPriorityNormal, &LED_TaskHandle);
  xTaskCreate(Color_led_Task, "Color_led_Task", 128, NULL, osPriorityNormal, &Color_led_TaskHandle);
  xTaskCreate(beepandLdr_on_Task, "beepandLdr_on_Task", 128, NULL, osPriorityNormal, NULL);
  xTaskCreate(keydelete_Task, "keydelete_Task", 128, NULL, osPriorityNormal, &keydelete_TaskHandle);
  xTaskCreate(uart_task, "uart_task", 128, NULL, osPriorityNormal, &uart_task_handle);
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

void LED_Task(void *argument)
{
  for(;;)
  {
    led_on();
    vTaskDelay(1000); // Delay for 1 second
    led_off();
    vTaskDelay(1000); // Delay for 1 second
  }
}

void Color_led_Task(void *argument)
{
  color_t green_color = {0, 1, 0}; // Green color
  color_t red_color = {1, 0, 0}; // Red color
  color_t blue_color = {0, 0, 1}; // Blue color

  colorQueue = xQueueCreate(1, sizeof(int)); // Create a queue for color changes

  int color;

  for(;;)
  {
    xQueueReceive(colorQueue, &color, portMAX_DELAY); // Wait for a color change request
    if (color == 100)
    {
      color_led_set_color(green_color);
 //     vTaskDelay(10);
    }
    else if (color == 200)
    {
      color_led_set_color(blue_color);
 //     vTaskDelay(10);
    }
    vTaskDelay(10);
  }
}

void beepandLdr_on_Task(void *argument)
{
  int color;
  for(;;)
  {
    GPIO_PinState ldr_state = get_ldr();
    if (ldr_state == GPIO_PIN_RESET) 
    {
      beep_on();
      color = 100; // Set color to green
      xQueueSend(colorQueue, &color, portMAX_DELAY);
    } 
    else 
    {
      beep_off();
      color = 200; // Set color to blue
      xQueueSend(colorQueue, &color, portMAX_DELAY);
    }
    vTaskDelay(500); // Delay for 500 milliseconds
  }
}

void keydelete_Task(void *argument)
{
  for(;;)
  {
    ulTaskNotifyTake(pdFALSE, portMAX_DELAY); // Wait for notification
    if(Color_led_TaskHandle != NULL)
    {
      vTaskDelete(Color_led_TaskHandle);
      Color_led_TaskHandle = NULL;   // Immediately set to NULL
    }
    vTaskDelay(100); // Delay to avoid bouncing
  }
}

void uart_task(void *argument)
{
  const char* str = "Welcome uart_test,Plase input CMD: \n";
	
  struct UART_Device *pdev = GetUARTDevice("uart1");
	pdev->Init(pdev, 115200, 'N', 8, 1);
	
  char buf[128] = {0};
	pdev->Send(pdev, (uint8_t*)str, strlen(str), 100);
	
  while (1)
  {
        /* 测试uart串坣收坑数杮 */
    memset(buf, 0,sizeof(buf));
    pdev->RecvByte(pdev, (uint8_t*)buf,100);
        //坑给串坣，在PC串坣终端进行显示�?
    pdev->Send(pdev, (uint8_t*)buf, strlen(buf), 100);
  }
}



/* USER CODE END Application */

