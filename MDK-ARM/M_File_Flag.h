/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          M_File_Flag.h
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#ifndef __M_FILE_FLAG_H__
#define __M_FILE_FLAG_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>
#include <stdarg.h>
#include <math.h>
#include <inttypes.h>
#include <stdarg.h>
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "iwdg.h"
#include "adc.h"

/*------------------ 第三方库  ------------------------*/

#include "cJSON.h"
/*------------------ 自定义  ------------------------*/
#include "pc_flash.h"

#include "em_drive.h"
#include "logic.h"

#include "M_File_Drive.h"
#include "M_File_Beep.h"
#include "M_File_Tools.h"
/************************ SYSTEM TIME TYPE STRUCT *****************************/

//#define _BEEP_FLAG_    1        //蜂鸣器开关
//#define _BEEP_TIM_  	 &htim2		//蜂鸣器使用的PWM定时器【自行配置】
//#define _BEEP_TIM_CH_  TIM_CHANNEL_1 		//蜂鸣器使用的PWM定时器通道【自行配置】

/*系统定时器调度标志*/

typedef struct
{
    uint8_t e_u_system_1ms       :1;  //1毫秒标志
    uint8_t e_u_system_10ms      :1;  //10毫秒标志
    uint8_t e_u_system_200ms     :1;  //200毫秒标志
    uint16_t e_w_system_500ms    :1;  //500毫秒标志

} TsOtherM_h_bits;


//板载2路ADC 相关
typedef struct
{
    /*板载2路ADC*/
    uint32_t e_dw_ADC_ConvertedValue[3];								  //adc接收类型
    float   e_du_In_12V_Voltage;											 		//输入12v电压
    float   e_du_IN_Current;													 		//电流检测
		uint32_t  e_du_HYCulCal;															//红外计算值
	 
	
		 /*------------------------------------------------------------------电机运动相关*/
		 uint16_t  MotorC_CountDown;										//电机运行倒计时
		 
	  /*------------------------------------------------------------------接收数据相关*/
    /* 电机数据接收相关 */

    /* 红外数据接收相关 */
    uint8_t e_u_Irda_RxFlag :1;//接收数据完成标志，0没有接收完、1接收完
    uint8_t e_u_Irda_RxBuff[256];//接收数据空间
    uint32_t e_wd_Irda_RxDtaSize;//接收数据长度
		
    /* 电池电压数据接收相关 */
		uint8_t e_u_Voltage_RxFlag 	:1;  //接收数据完成标志，0没有接收完、1接收完	
	  uint8_t ADC_Value_RxBuff[80] ;															//ADC实际采样值
		
		int  ADC_Integer_Value[4];							//ADC 电池采样值
				
		
	  /*------------------------------------------------------------------阀处理*/ 
		uint32_t Now_Fa_CountDown;	  //排液倒计数
		uint8_t Now_Fa_Type;					//当前阀排液类型  1 阴极  2阳极  3同时  0等待
		uint8_t Now_Fa_Runing_type;		//运行类型      0 默认   1开启    2停止
		uint8_t Now_Fa_Runing			:1;	//当前阀排液标志
		
				
} TsUserM_Flag;



//读取板载2路ADC的值
extern void FlagM_AdcReadValue(void);
extern void  FlagM_AdcReadHY_DuiValue(void);

extern void UartM_HY_Printf (char *fmt,...);


extern TsOtherM_h_bits sys_tim;//系统调度句柄结构
extern TsUserM_Flag TsUserM_h_Flag;

extern RTC_DateTypeDef Nowdate;   //获取日期结构体
extern RTC_TimeTypeDef Nowtime;   //获取时间结构体

/*其他文件的外部定义*/
//extern PC_TimerM_h_Handle ShutdownDeal;//关机处理定时器结构句柄
//extern PC_TimerM_h_Handle DLKZ_Handle;

void FlagM_Init(void);

extern void FlagM_System_LED_Drive(void);

extern void DelayM_ms(uint16_t ms);
extern void DelayM_us(uint32_t value);
#endif



