/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
#include "usart.h"

/* USER CODE BEGIN 0 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "uart_driver.h"


/* USER CODE END 0 */

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;

/* USART1 init function */

void MX_USART1_UART_Init(void)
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

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA1_Channel5;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart1_rx);

    /* USART1_TX Init */
    hdma_usart1_tx.Instance = DMA1_Channel4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart1_tx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

static SemaphoreHandle_t g_UART1_TX_Semaphore;
static uint8_t g_uart1_rx_buf[100];
static QueueHandle_t g_xUART1_RX_Queue;

//static SemaphoreHandle_t g_UART2_TX_Semaphore;
//static uint8_t g_uart2_rx_buf[100];
//static QueueHandle_t g_xUART2_RX_Queue;

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
//	if (huart == &huart2)
//	{
//		xSemaphoreGiveFromISR(g_UART2_TX_Semaphore, NULL);
//	}
	if (huart == &huart1)
	{
		xSemaphoreGiveFromISR(g_UART1_TX_Semaphore, NULL);
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
//	if (huart == &huart2)
//	{
//		/* write queue : g_uart4_rx_buf 100 bytes ==> queue */
//		for (int i = 0; i < 100; i++)
//		{
//			xQueueSendFromISR(g_xUART2_RX_Queue, (const void *)&g_uart2_rx_buf[i], NULL);
//		}
//		
//		/* re-start DMA+IDLE rx */
//		HAL_UARTEx_ReceiveToIdle_DMA(&huart2, g_uart2_rx_buf, 100);
//	}	
	
	if (huart == &huart1)
	{
		/* write queue : g_uart4_rx_buf 100 bytes ==> queue */
		for (int i = 0; i < 100; i++)
		{
			xQueueSendFromISR(g_xUART1_RX_Queue, (const void *)&g_uart1_rx_buf[i], NULL);
		}
		
		/* re-start DMA+IDLE rx */
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_uart1_rx_buf, 100);
	}	
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
//	if (huart == &huart2)
//	{
//		/* write queue : g_uart4_rx_buf Size bytes ==> queue */
//		for (int i = 0; i < Size; i++)
//		{
//			xQueueSendFromISR(g_xUART2_RX_Queue, (const void *)&g_uart2_rx_buf[i], NULL);
//		}
//		
//		/* re-start DMA+IDLE rx */
//		HAL_UARTEx_ReceiveToIdle_DMA(&huart2, g_uart2_rx_buf, 100);
//	}
	
	if (huart == &huart1)
	{
		/* write queue : g_uart4_rx_buf Size bytes ==> queue */
		for (int i = 0; i < Size; i++)
		{
			xQueueSendFromISR(g_xUART1_RX_Queue, (const void *)&g_uart1_rx_buf[i], NULL);
		}
		
		/* re-start DMA+IDLE rx */
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_uart1_rx_buf, 100);
	}	
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
//	if (huart == &huart2)
//	{
//		/* re-start DMA+IDLE rx */
//		HAL_UARTEx_ReceiveToIdle_DMA(&huart2, g_uart2_rx_buf, 100);
//	}	
	if (huart == &huart1)
	{
		/* re-start DMA+IDLE rx */
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_uart1_rx_buf, 100);
	}
}







//int UART2_GetData(struct UART_Device *pdev, uint8_t *pData, int timeout)
//{
//	if (pdPASS == xQueueReceive(g_xUART2_RX_Queue, pData, timeout))
//		return 0;
//	else
//		return -1;
//}

//int UART2_Rx_Start(struct UART_Device *pDev, int baud, char parity, int data_bit, int stop_bit)
//{
//	if (!g_xUART2_RX_Queue)
//	{
//		g_xUART2_RX_Queue = xQueueCreate(200, 1);
//		g_UART2_TX_Semaphore = xSemaphoreCreateBinary( );
//		
//		HAL_UARTEx_ReceiveToIdle_DMA(&huart2, g_uart2_rx_buf, 100);
//	}
//	return 0;
//}

//int UART2_Send(struct UART_Device *pDev, uint8_t *datas, uint32_t len, int timeout)
//{
//	HAL_UART_Transmit_DMA(&huart2, datas, len);
//	
//	/* 等待�?个信号量(为何不用mutex? 因为在中断里Give mutex会出�?) */
//	if (pdTRUE == xSemaphoreTake(g_UART2_TX_Semaphore, timeout))
//		return 0;
//	else
//		return -1;
//}

int UART1_GetData(struct UART_Device *pDev, uint8_t *pData, int timeout)
{
	if (pdPASS == xQueueReceive(g_xUART1_RX_Queue, pData, timeout))
		return 0;
	else
		return -1;
}

int UART1_Rx_Start(struct UART_Device *pDev, int baud, char parity, int data_bit, int stop_bit)
{
	if (!g_xUART1_RX_Queue)
	{
		g_xUART1_RX_Queue = xQueueCreate(200, 1);
		g_UART1_TX_Semaphore = xSemaphoreCreateBinary( );
		
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_uart1_rx_buf, 100);
	}
	return 0;
}

int UART1_Send(struct UART_Device *pDev, uint8_t *datas, uint32_t len, int timeout)
{
	HAL_UART_Transmit_DMA(&huart1, datas, len);
	
	/* 等待�?个信号量(为何不用mutex? 因为在中断里Give mutex会出�?) */
	if (pdTRUE == xSemaphoreTake(g_UART1_TX_Semaphore, timeout))
		return 0;
	else
		return -1;
}

struct UART_Device g_uart1_dev = {"uart1", UART1_Rx_Start, UART1_Send, UART1_GetData};


/* USER CODE END 1 */
