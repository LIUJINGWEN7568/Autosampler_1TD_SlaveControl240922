/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define CH4_Pin GPIO_PIN_1
#define CH4_GPIO_Port GPIOC
#define CH3_Pin GPIO_PIN_2
#define CH3_GPIO_Port GPIOC
#define High_Pin GPIO_PIN_3
#define High_GPIO_Port GPIOC
#define MotorEn_Pin GPIO_PIN_0
#define MotorEn_GPIO_Port GPIOA
#define CH5_ADC_Pin GPIO_PIN_1
#define CH5_ADC_GPIO_Port GPIOA
#define DIR_Pin GPIO_PIN_2
#define DIR_GPIO_Port GPIOA
#define STEP_Pin GPIO_PIN_3
#define STEP_GPIO_Port GPIOA
#define PC_Pin GPIO_PIN_4
#define PC_GPIO_Port GPIOA
#define IN1_2_Pin GPIO_PIN_5
#define IN1_2_GPIO_Port GPIOA
#define IN1_1_Pin GPIO_PIN_6
#define IN1_1_GPIO_Port GPIOA
#define PUMP_2_Pin GPIO_PIN_7   //ÐÂ°æ±¾ Ñô¼«ÅÅÒº·§
#define PUMP_2_GPIO_Port GPIOA
#define PUMP_1_Pin GPIO_PIN_4   //ÐÂ°æ±¾ Òõ¼«ÅÅÒº·§
#define PUMP_1_GPIO_Port GPIOC
#define VALVE_2_Pin GPIO_PIN_5
#define VALVE_2_GPIO_Port GPIOC
#define VALVE_1_Pin GPIO_PIN_0
#define VALVE_1_GPIO_Port GPIOB
#define ADC1_Pin GPIO_PIN_2
#define ADC1_GPIO_Port GPIOB
#define ADC2_Pin GPIO_PIN_10
#define ADC2_GPIO_Port GPIOB
#define STM32_LED_Pin GPIO_PIN_7
#define STM32_LED_GPIO_Port GPIOC
#define ON_OFF_Pin GPIO_PIN_9
#define ON_OFF_GPIO_Port GPIOC
#define BEER_Pin GPIO_PIN_10
#define BEER_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
