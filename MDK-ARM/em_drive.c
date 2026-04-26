/***********************************************************************
*Copyright(C),2019-2023,TTT
*Filename :            em_drive.c
*Author   :            古 月
*Created Date :        02/15/2023
Abstract :             42电机驱动控制模块
History :
V1.0.0 :Initial(by ZY , 02/15/2023)
***********************************************************************/
#include "em_drive.h"


/*******************************************************************************
*Name :            MoDrvM_EM42_Control_Accurate
*Syntax :          void MoDrvM_EM42_Control_Accurate(uint8_t LeMoDrvM_u_Status,uint32_t LeMoDrvM_dw_pulse,uint8_t LeMoDrvM_u_Dvc,uint8_t LeMoDrvM_u_Sp)
*Parameters(in) :
*                  LeMoDrvM_u_Status : 0 正转，1 反转
*                  LeMoDrvM_dw_pulse : 脉冲值
*                  LeMoDrvM_u_Dvc :    电机号
*                  LeMoDrvM_u_Sp :     转速(最大127)
*Parameters(out) : 无
*Return value :    无
*Description :     控制42步进电机,精准控制
********************************************************************************/
void MoDrvM_EM42_Control_Accurate(uint8_t LeMoDrvM_u_Status,uint32_t LeMoDrvM_dw_pulse,uint8_t LeMoDrvM_u_Dvc,uint8_t LeMoDrvM_u_Sp)
{

}



/*******************************************************************************
*Name :            MoDrvM_Motor1_Drive
*Syntax :          void MoDrvM_Motor1_Drive(uint8_t  LeMoDrvM_u_state)
*Parameters(in) :
*                  LeMoDrvM_u_state : 0停止 1正转 2反转
*Parameters(out) : 无
*Return value :    无
*Description :     电机驱动1 处理
********************************************************************************/
void MoDrvM_Motor1_Drive(uint8_t  LeMoDrvM_u_state)
{
    switch (LeMoDrvM_u_state)
    {
    case LogcM_EM42_C_STOP:
    {
        //DongLiKongZhi(0);//动力控制
        HAL_GPIO_WritePin(IN1_1_GPIO_Port, IN1_1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(IN1_2_GPIO_Port, IN1_2_Pin, GPIO_PIN_RESET);
    }
    break;

    case LogcM_EM42_C_BACK:   
    {
        //DongLiKongZhi(1);//动力控制
         HAL_GPIO_WritePin(IN1_1_GPIO_Port, IN1_1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(IN1_2_GPIO_Port, IN1_2_Pin, GPIO_PIN_SET);
    }
    break;

    case LogcM_EM42_C_FRONT:
    {
        //DongLiKongZhi(1);//动力控制
			  HAL_GPIO_WritePin(IN1_1_GPIO_Port, IN1_1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(IN1_2_GPIO_Port, IN1_2_Pin, GPIO_PIN_RESET);
    }
    break;

    case 3:
    {
        //DongLiKongZhi(1);//动力控制
        HAL_GPIO_WritePin(IN1_1_GPIO_Port, IN1_1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(IN1_2_GPIO_Port, IN1_2_Pin, GPIO_PIN_SET);
    }
    break;

    default :
    {
        //DongLiKongZhi(0);//动力控制
        HAL_GPIO_WritePin(IN1_1_GPIO_Port, IN1_1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(IN1_2_GPIO_Port, IN1_2_Pin, GPIO_PIN_RESET);
    }
    break;
    }
}


