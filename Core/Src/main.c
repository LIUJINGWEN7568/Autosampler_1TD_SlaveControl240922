/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "iwdg.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "M_File_Flag.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
int falg_1=0;
int falg_2=0;
int falg_3=0;
uint8_t cmd[3]= {0xe1,0xf7,0xD8};


uint8_t VideoMemory[64]= {0};


uint8_t Control=0;
uint8_t valve=0;

uint8_t Buffer[6];
uint8_t Length;
int t_falg;
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t deal1 =0;
uint8_t deal2 =0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
char buf[1024];                 //缓冲区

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
  MX_TIM2_Init();
  MX_TIM1_Init();
  MX_USART1_IRDA_Init();
  MX_IWDG_Init();
  MX_RTC_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);//打开系统调度定时器
  HAL_TIM_Base_Start(&htim1);//打开蜂鸣器定时器
		
	HAL_ADCEx_Calibration_Start(&hadc1);
  HAL_ADC_Start_DMA(&hadc1, TsUserM_h_Flag.e_dw_ADC_ConvertedValue, 3); 			// DMA ADC开启板载2路ADC
		
	__HAL_IRDA_ENABLE_IT(&hirda1, IRDA_IT_IDLE);  /*红外空闲中断使能*/		
	HAL_IRDA_Receive_DMA(&hirda1, TsUserM_h_Flag.e_u_Irda_RxBuff,256); //启动DMA接收
		
				
	__HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE); //空闲中断使能	
	HAL_UART_Receive_DMA(&huart3,TsUserM_h_Flag.ADC_Value_RxBuff,80); 	  //启动DMA接收		
	
//	HAL_UARTEx_ReceiveToIdle_DMA(&huart3,(uint8_t *)TsUserM_h_Flag.ADC_Value_RxBuff,80);	     	//快速切换阀串口				
		
  FlagM_Init(); 													 //FlagM 初始化 
	MOTOR_EN(1);
	//VsLogcM_h_UserHandle.e_dw_A_pulse = 2000;
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1)
    {			
        if(sys_tim.e_u_system_1ms) {					
            sys_tim.e_u_system_1ms = 0;
						FlagM_AdcReadValue();					//读取板载2路ADC的值
						FlagM_AdcReadHY_DuiValue();		//红外接近采样										
        }

        if(sys_tim.e_u_system_10ms) {
					
					LogcM_RxData_Deal();				  //数据接收处理					
				
					LogcM_GetAllStates();					//得到所有状态
				
					Battry_Main();								//进出电池判定
									
					LogcM_Motor_C_Control();			//无延迟阻断			
					
					LogcM_MotorActionExecution(); //28电机动作执行			
						
					
					
          sys_tim.e_u_system_10ms = 0;					
        }

        if(sys_tim.e_u_system_200ms) {											
            LogcM_ContinuousTransmission();//连续发送轮训数据给上位机
 		  		HAL_IWDG_Refresh(&hiwdg);
            sys_tim.e_u_system_200ms = 0;									
        }

        if(sys_tim.e_w_system_500ms) {
            sys_tim.e_w_system_500ms = 0;
					
//					if(deal1==1)
//					{
//						MOTOR_EN(1);
//					}
//					else
//					{
//						MOTOR_EN(0);
//					}
//					
//					if(deal2==1)
//					{
//						MOTOR_DIR(1);
//					}
//					else
//					{
//						MOTOR_DIR(0);
//					}
        }
				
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE
                              |RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 16;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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

#ifdef  USE_FULL_ASSERT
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
