/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "M_File_Flag.h"
/* USER CODE END 0 */

IRDA_HandleTypeDef hirda1;
UART_HandleTypeDef huart3;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart3_rx;

/* USART1 init function */

void MX_USART1_IRDA_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  hirda1.Instance = USART1;
  hirda1.Init.BaudRate = 115200;
  hirda1.Init.WordLength = IRDA_WORDLENGTH_8B;
  hirda1.Init.Parity = IRDA_PARITY_NONE;
  hirda1.Init.Mode = IRDA_MODE_TX_RX;
  hirda1.Init.Prescaler = 10;
  hirda1.Init.PowerMode = IRDA_POWERMODE_NORMAL;
  hirda1.Init.ClockPrescaler = IRDA_PRESCALER_DIV1;
  if (HAL_IRDA_Init(&hirda1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART3 init function */

void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

void HAL_IRDA_MspInit(IRDA_HandleTypeDef* irdaHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(irdaHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */

  /** Initializes the peripherals clocks
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;
    PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF0_USART1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA1_Channel2;
    hdma_usart1_rx.Init.Request = DMA_REQUEST_USART1_RX;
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

    __HAL_LINKDMA(irdaHandle,hdmarx,hdma_usart1_rx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspInit 0 */

  /* USER CODE END USART3_MspInit 0 */

    /* USART3 clock enable */
    __HAL_RCC_USART3_CLK_ENABLE();

    __HAL_RCC_GPIOD_CLK_ENABLE();
    /**USART3 GPIO Configuration
    PD8     ------> USART3_TX
    PD9     ------> USART3_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF0_USART3;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* USART3 DMA Init */
    /* USART3_RX Init */
    hdma_usart3_rx.Instance = DMA1_Channel3;
    hdma_usart3_rx.Init.Request = DMA_REQUEST_USART3_RX;
    hdma_usart3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart3_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart3_rx.Init.Mode = DMA_NORMAL;
    hdma_usart3_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart3_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart3_rx);

    /* USART3 interrupt Init */
    HAL_NVIC_SetPriority(USART3_4_LPUART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART3_4_LPUART1_IRQn);
  /* USER CODE BEGIN USART3_MspInit 1 */

  /* USER CODE END USART3_MspInit 1 */
  }
}

void HAL_IRDA_MspDeInit(IRDA_HandleTypeDef* irdaHandle)
{

  if(irdaHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_6|GPIO_PIN_7);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(irdaHandle->hdmarx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspDeInit 0 */

  /* USER CODE END USART3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART3_CLK_DISABLE();

    /**USART3 GPIO Configuration
    PD8     ------> USART3_TX
    PD9     ------> USART3_RX
    */
    HAL_GPIO_DeInit(GPIOD, GPIO_PIN_8|GPIO_PIN_9);

    /* USART3 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);

    /* USART3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART3_4_LPUART1_IRQn);
  /* USER CODE BEGIN USART3_MspDeInit 1 */

  /* USER CODE END USART3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */


/*******************************************************************************
*Name :            LogcM_IrdaRxITCallback
*Syntax :          void LogcM_IrdaRxITCallback(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     红外接收中断回调函数
********************************************************************************/
void LogcM_IrdaRxITCallback(void)
{

   if(__HAL_IRDA_GET_IT(&hirda1,IRDA_IT_IDLE)!= RESET)					//如果接受到了一帧数据
    {
       __HAL_UART_CLEAR_IDLEFLAG(&hirda1);												//清除标志位	

        HAL_IRDA_DMAStop(&hirda1);
        TsUserM_h_Flag.e_u_Irda_RxFlag = 1;//数据接收完毕

        HAL_IRDA_Receive_DMA(&hirda1,TsUserM_h_Flag.e_u_Irda_RxBuff,256);// 启动DMA接收
    }

    if(__HAL_IRDA_GET_FLAG(&hirda1,IRDA_FLAG_FE)!= RESET)//帧错误
    {
        __HAL_IRDA_CLEAR_FEFLAG(&hirda1);//清除标志位
    }

    if(__HAL_IRDA_GET_FLAG(&hirda1,IRDA_FLAG_ORE)!= RESET)//超限错误
    {
        __HAL_IRDA_CLEAR_OREFLAG(&hirda1);//清除标志位
    }

    if(__HAL_IRDA_GET_FLAG(&hirda1,IRDA_FLAG_NE)!= RESET)//噪声错误
    {
        __HAL_IRDA_CLEAR_NEFLAG(&hirda1);//清除标志位
    }
		
}


///*******************************************************************************
//Name           	 :HAL_UARTEx_RxEventCallback
//Syntax           :void UartM_Uart1_IT_DRV_ReceiveCallback(void)
//Parameters(in)   :None              :-
//Parameters(out)  :None              :-
//Return value     :-                 :-
//Description      :
//|******************************************************************************/
//void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
//{
//    if(huart->Instance == USART3)     //快速切换阀处理
//    {
//        TsUserM_h_Flag.e_u_Voltage_RxFlag = 1;
//				
//        if(__HAL_UART_GET_FLAG(&huart3, UART_FLAG_FE) != RESET) //帧错误
//        {
//            __HAL_UART_CLEAR_FEFLAG(&huart3);//清除标志位
//        }

//        if(__HAL_UART_GET_FLAG(&huart3, UART_FLAG_ORE) != RESET) //超限错误
//        {
//            __HAL_UART_CLEAR_OREFLAG(&huart3);//清除标志位
//        }

//        if(__HAL_UART_GET_FLAG(&huart3, UART_FLAG_NE) != RESET) //噪声错误
//        {
//            __HAL_UART_CLEAR_NEFLAG(&huart3);//清除标志位
//        }
//				HAL_UARTEx_ReceiveToIdle_DMA(&huart3,(uint8_t *)TsUserM_h_Flag.ADC_Value_RxBuff,80);	 //快速切换阀串口		     	
//    }
//}
void LogcM_ValtageRxITCallback(void)
{
    if(__HAL_UART_GET_FLAG(&huart3,UART_FLAG_IDLE)!= RESET)//如果接受到了一帧数据
    {
        __HAL_UART_CLEAR_IDLEFLAG(&huart3);//清除标志位

        HAL_UART_DMAStop(&huart3); //停止DMA

        TsUserM_h_Flag.e_u_Voltage_RxFlag = 1;//数据接收完毕

        HAL_UART_Receive_DMA(&huart3,TsUserM_h_Flag.ADC_Value_RxBuff,80);// 启动DMA接收
    }
		
    if(__HAL_UART_GET_FLAG(&huart3,UART_FLAG_FE)!= RESET)//帧错误
    {
        __HAL_UART_CLEAR_FEFLAG(&huart3);//清除标志位

    }

    if(__HAL_UART_GET_FLAG(&huart3,UART_FLAG_ORE)!= RESET)//超限错误
    {
        __HAL_UART_CLEAR_OREFLAG(&huart3);//清除标志位

    }

    if(__HAL_UART_GET_FLAG(&huart3,UART_FLAG_NE)!= RESET)//噪声错误
    {
        __HAL_UART_CLEAR_NEFLAG(&huart3);//清除标志位
    }
		
}

/* USER CODE END 1 */
