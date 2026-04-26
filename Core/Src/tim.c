/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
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
#include "tim.h"

/* USER CODE BEGIN 0 */
#include "M_File_Flag.h"
/* USER CODE END 0 */

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;

/* TIM1 init function */
void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 63;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 1000;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 20;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}
/* TIM2 init function */
void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 63;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 100;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef* tim_pwmHandle)
{

  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(tim_pwmHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspInit 0 */

  /* USER CODE END TIM1_MspInit 0 */

  /** Initializes the peripherals clocks
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_TIM1;
    PeriphClkInit.Tim1ClockSelection = RCC_TIM1CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* TIM1 clock enable */
    __HAL_RCC_TIM1_CLK_ENABLE();
  /* USER CODE BEGIN TIM1_MspInit 1 */

  /* USER CODE END TIM1_MspInit 1 */
  }
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspInit 0 */

  /* USER CODE END TIM2_MspInit 0 */

    /* TIM2 clock enable */
    __HAL_RCC_TIM2_CLK_ENABLE();

    /* TIM2 interrupt Init */
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspInit 1 */

  /* USER CODE END TIM2_MspInit 1 */
  }
}
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(timHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspPostInit 0 */

  /* USER CODE END TIM1_MspPostInit 0 */

    __HAL_RCC_GPIOC_CLK_ENABLE();
    /**TIM1 GPIO Configuration
    PC10     ------> TIM1_CH3
    */
    GPIO_InitStruct.Pin = BEER_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM1;
    HAL_GPIO_Init(BEER_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN TIM1_MspPostInit 1 */

  /* USER CODE END TIM1_MspPostInit 1 */
  }

}

void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef* tim_pwmHandle)
{

  if(tim_pwmHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspDeInit 0 */

  /* USER CODE END TIM1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM1_CLK_DISABLE();
  /* USER CODE BEGIN TIM1_MspDeInit 1 */

  /* USER CODE END TIM1_MspDeInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspDeInit 0 */

  /* USER CODE END TIM2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM2_CLK_DISABLE();

    /* TIM2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspDeInit 1 */

  /* USER CODE END TIM2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
/*******************************************************************************
*Name :            HAL_TIM_PeriodElapsedCallback
*Syntax :          void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
*Parameters(in) :
*                  htim :TIM_HandleTypeDef 定时器结构变量
*Parameters(out) : 无
*Return value :    无
*Description :     系统定时器回调函数
********************************************************************************/
#define  INTERVAL_TIME  40  //间隔开启阀间隔时间 

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    static uint8_t system10ms_cnt =0;
    static uint8_t system200ms_cnt =0;
    static uint16_t system500ms_cnt =0;

    if(htim->Instance == TIM2)		//系统调度周期定时器		10ms		200ms		500ms
    {
        sys_tim.e_u_system_1ms = 1;   
			
        if((++system10ms_cnt) >= 10)
        {
            system10ms_cnt =0;
            sys_tim.e_u_system_10ms = 1;
					
						LogicM_Motor_A_Counter();
            BeepM_RuningDeal();//蜂鸣器处理
						
						if(VsLogcM_h_Handle.e_dw_C_Count>0)
						{
							 VsLogcM_h_Handle.e_dw_C_Count--;
						}
						
//						pc_timer_Deal(&ShutdownDeal);
//						pc_timer_Deal(&DLKZ_Handle);
						
						 //判定打嗝模式					
					if(TsUserM_h_Flag.Now_Fa_Runing == 1)
					{
						if(TsUserM_h_Flag.Now_Fa_Runing_type == 1)
						{
							if(TsUserM_h_Flag.Now_Fa_CountDown>0) 
							{
								TsUserM_h_Flag.Now_Fa_CountDown --;
								if(TsUserM_h_Flag.Now_Fa_CountDown%INTERVAL_TIME==0)
								{
									switch(TsUserM_h_Flag.Now_Fa_Type)
									{
										case 1:LogcM_ValToggle(1);break;
										case 2:LogcM_ValToggle(2);break;
										case 3:LogcM_ValToggle(3);break;
										default:{
											TsUserM_h_Flag.Now_Fa_Runing = 0;											
										}break;
									}
								}
							}
							else  //打嗝结束 直接输出
							{
								switch(TsUserM_h_Flag.Now_Fa_Type)
								{
									case 1:LogcM_ValControl(1,1); break;
									case 2:LogcM_ValControl(1,2); break;
									case 3:LogcM_ValControl(1,3); break;
									default:break;
								}
								TsUserM_h_Flag.Now_Fa_Runing = 0;								
							}
						}
						else if(TsUserM_h_Flag.Now_Fa_Runing_type == 2)
						{							
							if(TsUserM_h_Flag.Now_Fa_CountDown>0) 
							{							
								TsUserM_h_Flag.Now_Fa_CountDown --;
								if(TsUserM_h_Flag.Now_Fa_CountDown%INTERVAL_TIME==0)
								{
									switch(TsUserM_h_Flag.Now_Fa_Type)
									{
										case 1:LogcM_ValToggle(1);break;
										case 2:LogcM_ValToggle(2);break;
										case 3:LogcM_ValToggle(3);break;
										default:{TsUserM_h_Flag.Now_Fa_Runing = 0;}break;
									}
								}
							}
							else
							{
								switch(TsUserM_h_Flag.Now_Fa_Type)
								{
									case 1:LogcM_ValControl(0,1); break;
									case 2:LogcM_ValControl(0,2); break;
									case 3:LogcM_ValControl(0,3);break;								
									default:break;
								}								
								TsUserM_h_Flag.Now_Fa_Runing = 0;																
							}
						}
						else
						{
							TsUserM_h_Flag.Now_Fa_Runing = 0;
						}
					}
					else
					{
						//标志位都清理了
						if(TsUserM_h_Flag.Now_Fa_CountDown != 0) TsUserM_h_Flag.Now_Fa_CountDown = 0;
						if(TsUserM_h_Flag.Now_Fa_Type != 0)  TsUserM_h_Flag.Now_Fa_Type = 0;
						if(TsUserM_h_Flag.Now_Fa_Runing_type != 0) TsUserM_h_Flag.Now_Fa_Runing_type = 0;
					}
						
					
        }

        if((++system200ms_cnt) >= 200)
        {
          system200ms_cnt =0;
          sys_tim.e_u_system_200ms = 1;
					
         
        }

        if((++system500ms_cnt) >= 500)
        {
            system500ms_cnt =0;
            sys_tim.e_w_system_500ms = 1;           
            FlagM_System_LED_Drive();//系统LED切换
										
						HAL_RTC_GetTime(&hrtc, &Nowtime, RTC_FORMAT_BIN);//必须先获取时间	
						HAL_RTC_GetDate(&hrtc, &Nowdate, RTC_FORMAT_BIN);//再获取日期，否者读不出实时时间	
        }
    }

}

/* USER CODE END 1 */
