/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          M_File_Flag.h
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#ifndef __M_FILE_DRIVE_H__
#define __M_FILE_DRIVE_H__

#include "M_File_Flag.h"

#define  MOTOR_EN(n) if(n) HAL_GPIO_WritePin(MotorEn_GPIO_Port, MotorEn_Pin, GPIO_PIN_RESET); \
                    	else  HAL_GPIO_WritePin(MotorEn_GPIO_Port, MotorEn_Pin, GPIO_PIN_RESET);
		
#define  MOTOR_DIR(n) if(n) HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_RESET); \
	                      else  HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_SET);
																							
#define  MOTOR_STEP(n) if(n) HAL_GPIO_WritePin(STEP_GPIO_Port, STEP_Pin, GPIO_PIN_SET); \
	                      else  HAL_GPIO_WritePin(STEP_GPIO_Port, STEP_Pin, GPIO_PIN_RESET);


//C轴电机控制
extern void LogcM_Motor_C_Control(void);

//设置电机C状态，电机状态为0时才能设置，返回 0设置错误,1设置正确
extern uint8_t LogcM_SetMotor_C_Action(uint8_t Action);

extern uint8_t LogcM_Motor_A_Stop(void);


extern uint8_t LogcM_Motor_A_Run(uint8_t Dir,uint16_t Count);

extern uint8_t LogcM_Motor_A_ControlAccurate(void);
extern void LogicM_Motor_A_Counter(void);
#endif


