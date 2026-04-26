/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          logic.h
*Author  :          ZY
*Created Date :     08/09/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#ifndef __LOGIC_H__
#define __LOGIC_H__

#include "M_File_Flag.h"

#define LOGCM_SAVEHANDLE_SAVE_ADDRESS  0x0801D000 //逻辑模块保存用户数据句柄 保存地址


#define LERUNTIMES_ALARM 	3			//报警时蜂鸣器执行次数
#define LEKEEPOUTTIME			80		//传入蜂鸣器保持时间
#define LESTOPTIME				80		//传入蜂鸣器停止保持时间


//A轴电机
#define LogcM_EM42_A_DECLINE 		MoDrvM_EM42_ZZ		//下降
#define LogcM_EM42_A_RISE				MoDrvM_EM42_FZ		//收回，【需要测试】

//C轴电机
#define LogcM_EM42_C_FRONT 			1		//伸出
#define LogcM_EM42_C_BACK		 		2		//收回
#define LogcM_EM42_C_STOP		 		0		//停止


#define LogcM_EM_Sp			5								//电机转速
#define LogcM_Dvc_A				(0xe0+1)			//A轴电机设备号


/*
逻辑模块用户存储句柄结构
*/
typedef struct
{
    uint8_t e_u_Flag;//保存标志，存储过数据默认0x45，非0x45没存储;
    uint8_t e_u_SaveFlag_A_pulse :1;//1已存储，0为存储


    uint32_t e_dw_A_pulse;//A轴标定的脉冲值

} TsLogcM_h_UserHandle;






/*
逻辑模块句柄结构

*/
typedef struct
{								
//    uint8_t e_u_State_CH1 			:1;					//状态，0、1
 //   uint8_t e_u_State_CH2 			:1;					//状态，0、1

    uint8_t e_u_CalibrationFlag :1;					//校准标志
	
    uint8_t e_u_IsBattery 			:1;					//电池是否在线，1在线，0不在线
		uint8_t e_u_InputBattery		:1;					//放入电池标志
	
	
	
    float e_dw_BatteryVoltage;							//电池电压

    uint8_t e_u_Valve1Status 		:1;					//阴极排液阀     0：表示闭合      1表示开阀
    uint8_t e_u_Valve2Status 		:1;					//阳极排液阀     0：表示闭合      1表示开阀

    /*------------------------------------------------------------------电机控制相关*/
    uint8_t e_u_RunStatus :1;								//电机运行状态，0-停止、1正在运行

    uint32_t e_dw_A_pulse;//转动的脉冲
	
    uint8_t e_u_cmd;//电机执行命令，0-空闲、1上升、2下降、3停止
		
		uint8_t e_u_ExitBatteryCmd 	:1;				//退出电池命令标志位
		

    uint32_t e_dw_RecordPulse;//记录移动的脉冲数

  
    uint8_t e_u_A_Status 		:2;				 		 //A轴状态，0-空闲、1上升 、2降下、3错误
    uint8_t e_u_A_Action 		:3;				 		 //A轴动作，0-空闲、1上升 、2降下、3精准控制、5停止
    uint32_t DescendingTiming;			 			 //电机下降计时        
		 

    uint32_t  e_dw_MotorRetTimeOut;//电机反馈超时时长，毫秒
    uint32_t  e_dw_MotorRiseTimeOut;//电机上升(收回)超时时长，毫秒
        

		//C轴电机相关
    uint8_t e_u_C_Status :2;  //C轴当前状态，0-空闲、1前移、2收回、3错误
    uint8_t e_u_C_Action :2;  //C轴动作，0-空闲、1前移、2收回
    uint32_t e_dw_C_Time;		  //C轴前移时长,毫秒，计时完则判定为到达前移点
    uint32_t e_dw_C_Count;	  //C轴前移计时,毫秒，计时完则判定为到达前移点
    uint32_t e_wd_C_OutTime;  //超时时长
		
		//A轴电机相关
		uint32_t e_dw_MotorRunCount;		      //计数使用
		uint8_t  e_u_Motor_RunState		:1;     //使能计数标志
		
		
    /*------------------------------------------------------------------标定相关*/
} TsLogcM_h_Handle;









//逻辑模块句柄
extern TsLogcM_h_Handle VsLogcM_h_Handle;
extern TsLogcM_h_UserHandle VsLogcM_h_UserHandle;//用户数据结构句柄




//逻辑模块初始化
void LogcM_Init(void);


/*------------------------------------------------------------------其他控制*/
//阴极室排液阀 valve：1
//阳极室排液阀 valve：2
//注液阀控制，Control：0-注射、1-停止，valve：1-阀1泵1、2-阀2泵2
uint8_t LogcM_ValveControl(uint8_t Control,uint8_t valve);
void LogcM_ValControl(uint8_t Control,uint8_t valve);
void LogcM_ValToggle(uint8_t valve);
//开关机控制，Control：0-关机、1-开机
void LogcM_ON_OFFControl(uint8_t Control);

//关机处理
void LogcM_ShutdownDeal(void);

/*------------------------------------------------------------------电机控制相关*/

//设置电机A状态，电机状态为0时才能设置，返回 0设置错误,1设置正确
uint8_t LogcM_SetMotorActionExecution(uint8_t Action);
//28电机动作执行
void LogcM_MotorActionExecution(void);

/*------------------------------------------------------------------状态获取*/
//得到所有状态
void LogcM_GetAllStates(void);

/*------------------------------------------------------------------接收数据处理*/
//接收数据处理
void LogcM_RxData_Deal(void);


//接收红外返回数据处理
void LogcM_Irda_Data_Deal(uint8_t* data,uint32_t size);


/*------------------------------------------------------------------数据保存*/
//保存LogcM保存的数据
uint32_t LogcM_dw_Save_UserData_Direct(void);


/*------------------------------------------------------------------发送数据相关*/
//连续发送数据给红外
extern void LogcM_ContinuousTransmission(void);

/*------------------------------------------------------------------串口中断回调*/
extern void Battry_Main(void);

#endif

