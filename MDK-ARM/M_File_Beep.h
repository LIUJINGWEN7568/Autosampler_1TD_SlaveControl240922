/** *****************************************************************
* Copyright (C), 2019-2023, TTT
* Filename:          M_File_Beep.h
* Author  :          ZY
* Created Date :     15/03/2023
* Abstract   :       蜂鸣器处理
* History :
* V1.0.0   : Initial (by ZY，15/03/2023)
***************************************************************** */
#ifndef __M_FILE_BEEP_H__
#define __M_FILE_BEEP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

typedef struct{		
	uint8_t RunType;					 //运行类型  0默认硬件定时器   1. 模拟模式			
}BeepM_Flag;

/** 蜂鸣器用户接口
* @LeRunTimes ：  传入蜂鸣器执行次数
* @LeKeepOutTime：传入蜂鸣器保持时间
* @LeStopTime ：  传入蜂鸣器停止保持时间
*/
extern void BeepM_RuningSetting(uint8_t LeRunTimes,uint16_t LeKeepOutTime,uint16_t LeStopTime);

/** 蜂鸣器运行处理 (需要放到对应定时器回调下面)
*/
extern void BeepM_RuningDeal(void);

/** 蜂鸣器初始化 
* @InitConfig ： 定义初始化类型
*/
extern void BeepM_Init(BeepM_Flag * InitConfig);


/* ReDefine ------------------------------------------------------------------*/
/** 蜂鸣器用户接口---------------------(仅硬件模式下 重写有效)
* @StartStop   开始停止  0 停止  1 开始
*/
extern __weak void BeepM_Dispatch(uint8_t  StartStop);

/** 蜂鸣器用户接口--------------------(仅软件件模式下 重写有效)
* @StartStop   开始停止  0 停止(指定引脚置低)    1 开始(指定引脚反转)
*/
extern __weak void  BeepM_DispatchSimulate(uint8_t  StartStop);
#endif



