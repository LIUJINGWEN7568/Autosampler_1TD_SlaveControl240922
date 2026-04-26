/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          EM_DRIVE_H_.c
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#ifndef __EM_DRIVE_H__
#define __EM_DRIVE_H__


#include "M_File_Flag.h"

#define MoDrvM_EM42_ZZ 0	//正转
#define MoDrvM_EM42_FZ 1	//反转
#define MoDrvM_EM42_TZ 2	//停止

//直流电机
//#define MoDrvM_EMDC_ZZ 1	//正转
//#define MoDrvM_EMDC_FZ 2	//反转
//#define MoDrvM_EMDC_TZ 0	//停止



/*-------------------------------------------------------------步进电机控制*/

//控制42步进电机,精准控制
void MoDrvM_EM42_Control_Accurate(uint8_t LeMoDrvM_u_Status,uint32_t LeMoDrvM_dw_pulse,uint8_t LeMoDrvM_u_Dvc,uint8_t LeMoDrvM_u_Sp);


//控制42步进电机,速度和正反转
void MoDrvM_EM42_Control_SpFR(uint8_t LeMoDrvM_u_Status,uint8_t LeMoDrvM_u_Dvc,uint8_t LeMoDrvM_u_Sp);



/*-------------------------------------------------------------直流电机控制*/

//直流电机控制，0停止 1默认正转 2默认反转
void MoDrvM_Motor1_Drive(uint8_t  LeMoDrvM_u_state);

#endif






