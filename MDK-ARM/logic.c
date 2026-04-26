/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          logic.c
*Author  :          ZY
*Created Date :     08/09/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#include "logic.h"


TsLogcM_h_Handle     VsLogcM_h_Handle;//逻辑模块句柄
//PC_TimerM_h_Handle   ShutdownDeal;//关机处理定时器结构句柄
TsLogcM_h_UserHandle VsLogcM_h_UserHandle;//用户数据结构句柄


uint8_t paiye_Value[2] = {0};

void LogcM_GetMotorPulse(uint8_t LeMoDrvM_u_Dvc);
void Deal_ValveControl(uint8_t OnOff, uint8_t numb);
void LogcM_ADC_DataAcc_Deal(char* data);
/*******************************************************************************
*Name :            LogcM_Get_Zero_State
*Syntax :          void LogcM_Get_Zero_State(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     获取零点判定
********************************************************************************/
void LogcM_Get_Zero_State(void)
{
	if(HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin) == 0){ 
		 VsLogcM_h_Handle.e_u_C_Status = 2; //C轴电机收回状态
	}else{} //空闲
	 
	if(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) == 0){
		 VsLogcM_h_Handle.e_u_A_Status = 1;  //A轴电机收回状态
	}else{}  //空闲
}




/*******************************************************************************
*Name :            LogcM_RxData_Deal
*Syntax :          void LogcM_RxData_Deal(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     接收数据处理
********************************************************************************/

void LogcM_RxData_Deal(void)
{

    //接收红外返回数据处理
    if(TsUserM_h_Flag.e_u_Irda_RxFlag == 1)//收到数据
    {
			  TsUserM_h_Flag.e_u_Irda_RxFlag = 0;//清除接收完成标志
        LogcM_Irda_Data_Deal(TsUserM_h_Flag.e_u_Irda_RxBuff,0);
        memset(TsUserM_h_Flag.e_u_Irda_RxBuff,0,256);      
    }
		
		
		if(TsUserM_h_Flag.e_u_Voltage_RxFlag == 1)
		{
			TsUserM_h_Flag.e_u_Voltage_RxFlag = 0;
			LogcM_ADC_DataAcc_Deal((char *)TsUserM_h_Flag.ADC_Value_RxBuff);
			memset(TsUserM_h_Flag.ADC_Value_RxBuff,0,80);    
		}		
		
		Deal_ValveControl(paiye_Value[0],paiye_Value[1]);	
}

/*******************************************************************************
*Name :            LogcM_ADC_DataAcc_Deal
*Syntax :          void LogcM_ADC_DataAcc_Deal(char* data)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     接收数据处理
********************************************************************************/
void LogcM_ADC_DataAcc_Deal(char* data)
{
	int Ger_Num = 0;
	char *split_once[10];	

	if((data[0]=='{')&&(data[strlen(data)-1]=='}'))
	{				 			
	 ToolsM_Trim(data);  //去头尾
	 ToolsM_split(data,",",split_once,&Ger_Num);  //分离逗号	
	 if(ToolsM_strcmp1(split_once[0],"Vat")){			 
		 TsUserM_h_Flag.ADC_Integer_Value[0] = atoi(split_once[1]);
		 TsUserM_h_Flag.ADC_Integer_Value[1] = atoi(split_once[2]);
		 TsUserM_h_Flag.ADC_Integer_Value[2] = atoi(split_once[3]);
		 TsUserM_h_Flag.ADC_Integer_Value[3] = atoi(split_once[4]);						 
	  }			
	}
}





cJSON* VpLogcM_cJSON_Root   = NULL;
cJSON* VpLogcM_cJSON_Command = NULL;
cJSON* VpLogcM_cJSON_Param = NULL;
cJSON* VpLogcM_cJSON_Type = NULL;
char temp_int32=0;
uint32_t temp_uint32=0;
uint8_t  Accinfp = 0;
/*******************************************************************************
*Name :            LogcM_Irda_Data_Deal
*Syntax :          void LogcM_Irda_Data_Deal(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     接收红外返回数据处理
********************************************************************************/
void LogcM_Irda_Data_Deal(uint8_t* data,uint32_t size)
{
    /* 解析整段数据 */
    VpLogcM_cJSON_Root = cJSON_Parse((char *)data);
    if(VpLogcM_cJSON_Root != NULL)
    {
        //拿到当前对应 命令的键
        if(ToolsM_strcmp1(cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Dvc")->valuestring,"Slave"))
        {
            VpLogcM_cJSON_Type  = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Type");
					
            if(ToolsM_strcmp1(VpLogcM_cJSON_Type->valuestring,"Cmd") )
            {
                VpLogcM_cJSON_Command = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Command");

								//消息轮询	
                if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"info"))
                {   								
                  Accinfp = 1;
                }
								
								//复位设备
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Restart")) 
                {  
                    UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Restart\",\"State\":\"OK\"}");
                    HAL_NVIC_SystemReset();//复位
										BeepM_RuningSetting(1,80,10);
                }
								
								//关机指令
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Close") )
                {   
//                 	UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Close\",\"State\":\"OK\"}");
//                 	pc_timer_start(&ShutdownDeal);		//关机计时开始
										BeepM_RuningSetting(1,80,10);
                }
								
								//C轴收回
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Back"))
                {   
                    if(LogcM_SetMotor_C_Action(LogcM_EM42_C_BACK))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Back\",\"State\":\"OK\"}");
                    }
                    else
                    {
												BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Back\",\"State\":\"ERR\"}");
                    }
										BeepM_RuningSetting(1,80,10);
                }
								
								
								//C轴伸出
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Extend") )
                {   
                    if(LogcM_SetMotor_C_Action(LogcM_EM42_C_FRONT))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Extend\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                      UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Extend\",\"State\":\"ERR\"}");
                    }
                }
								
								//A轴下压
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Down") )
                {   
                    if(LogcM_SetMotorActionExecution(2))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Down\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Down\",\"State\":\"ERR\"}");
                    }
										BeepM_RuningSetting(1,80,10);
                }
								
								//A轴抬起
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Up"))
                {   
                    if(LogcM_SetMotorActionExecution(1))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Up\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Up\",\"State\":\"ERR\"}");
                    }
                }
																
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Yin") )
                {   //阴极室排液阀操作                    
                    paiye_Value[0] = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Value")->valueint;
										paiye_Value[1] = 1;
										//BeepM_RuningSetting(1,80,10);
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Yang"))
                {   //阳极室排液阀操作
                      paiye_Value[0] = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Value")->valueint;
											paiye_Value[1] = 2;
										//BeepM_RuningSetting(1,80,10);
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"Broth") )
                {  //阴极、阳极室排液阀同时操作
									  paiye_Value[0] = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Value")->valueint;
                  	paiye_Value[1] = 3;
                }
								else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"ExitBat"))  
								{	 //退出电池						
									 BeepM_RuningSetting(1,80,10);
									 if(VsLogcM_h_Handle.e_u_ExitBatteryCmd == 0 ) VsLogcM_h_Handle.e_u_ExitBatteryCmd = 1;
								}
            }
        }
        //拿到当前对应 命令的键
        else if(ToolsM_strcmp1(cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Dvc")->valuestring,"SI") )
        {

            VpLogcM_cJSON_Type  = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Type");

            //标定模式
            if(ToolsM_strcmp1(VpLogcM_cJSON_Type->valuestring,"Calibration"))/*------------------------------------------------------------------------------------------------------------------------------*/
            {
                VsLogcM_h_Handle.e_u_CalibrationFlag = 1;

                VpLogcM_cJSON_Command = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Command");

                if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"AUp") )
                {   //{"Dvc":"SI","Type":"Calibration","Command":"AUp",“Value”:200}A轴上/下移动
                    //标定时电机移动的脉冲值
                    VsLogcM_h_Handle.e_dw_A_pulse = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Value")->valueint;

									//命令，电机方向
                    VsLogcM_h_Handle.e_u_cmd = 1;
									 //VsLogcM_h_Handle.e_dw_A_pulse *= 0x28;
                    //功能：A轴上/下移动
                   LogcM_SetMotorActionExecution(3);

                    //LogcM_Motor_A_ControlAccurate();
//                    UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"AUp\",\"State\":\"OK\"}");
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"ADown"))
                {   //{"Dvc":"SI","Type":"Calibration","Command":"ADown",“Value”:200}
                    //标定时电机移动的脉冲值
                    VsLogcM_h_Handle.e_dw_A_pulse = cJSON_GetObjectItem(VpLogcM_cJSON_Root,"Value")->valueint;

									  // VsLogcM_h_Handle.e_dw_A_pulse *= 0x28;
                    //功能：A轴上/下移动
									  //命令，电机方向
                    VsLogcM_h_Handle.e_u_cmd = 2;
										//LogcM_Motor_A_ControlAccurate();
                    LogcM_SetMotorActionExecution(3);

                  
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"OkPointA"))
                {   //{"Dvc":"SI","Type":"Calibration","Command":"OkPointA","Piont":1}

                    //功能：A轴上定点
                    VsLogcM_h_UserHandle.e_u_SaveFlag_A_pulse = 1;
                    VsLogcM_h_UserHandle.e_dw_A_pulse = VsLogcM_h_Handle.e_dw_RecordPulse;
                    if(LogcM_dw_Save_UserData_Direct() == 0)//保存标定值成功
                    {
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"OkPointA\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"OkPointA\",\"State\":\"ERR\"}");
                    }
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"AZero") )
                {   //{"Dvc":"SI","Type":"Calibration","Command":"AZero"}
                    //功能：A轴回原点
                    LogcM_SetMotorActionExecution(1);
                    UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"AZero\",\"State\":\"OK\"}");
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"CZero") )
                {   //{"Dvc":"SI","Type":"Calibration","Command":"CZero"}
                    //功能：C轴回原点
                    if(LogcM_SetMotor_C_Action(LogcM_EM42_C_BACK))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"CZero\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"CZero\",\"State\":\"ERR\"}");
                    }
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"FrontC") )
                {
                    //功能：C轴前移
                    if(LogcM_SetMotor_C_Action(LogcM_EM42_C_FRONT))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"FrontC\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"FrontC\",\"State\":\"ERR\"}");
                    }
                }
                else if(ToolsM_strcmp1(VpLogcM_cJSON_Command->valuestring,"BackC") )
                {
                    //功能：C轴收回
                    if(LogcM_SetMotor_C_Action(LogcM_EM42_C_BACK))
                    {
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"BackC\",\"State\":\"OK\"}");
                    }
                    else
                    {
											BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
                        UartM_HY_Printf("{\"Dvc\":\"SI\",\"Res\":\"BackC\",\"State\":\"ERR\"}");
                    }
                }
            }
        }				
        //清理缓存数据
        cJSON_Delete(VpLogcM_cJSON_Root);
    }
}





/*
""Dvc"":""Slave""              设备：单通道进样 SI为缩写
""Res"":""info""                反馈：消息

""Vol"": 123                  当前供电电压( 默认*10 不带小数点)
""MRun"":	 1                  电机运行标志  1：表示电机转动  0表示停止
""Axle_C"":1                  C轴电机位置   0:   表示未知位置 1：伸出位置  2：缩回位置
""Axle_A"":1                  A轴电机位置   0:   表示未知位置 1：上升位置  2：下压位置
""Valve1"":1                  阴极排液阀     0：表示闭合      1表示开阀
""Valve2"":1                  阳极排液阀     0：表示闭合      1表示开阀
""TVol"":""128534834""   进样电池电压读取( 默认*10 ^6   uV不带小数点) "

*/

/*串口中断回调----------------------------------------------------------------------------------------------------------*/

/*******************************************************************************
*Name :            LogcM_IrdaRxITCallback
*Syntax :          void LogcM_IrdaRxITCallback(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     红外接收中断回调函数
********************************************************************************/
void  Deal_ValveControl(uint8_t OnOff, uint8_t numb)
{
	if(numb!=0)
	{
		switch(numb)
		{
			case 1:{
			   if(LogcM_ValveControl(OnOff,numb))
					{
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Yin\",\"State\":\"OK\"}");
					}
					else
					{
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Yin\",\"State\":\"ERR\"}");
					}
					paiye_Value[0] = 0;
					paiye_Value[1] = 0;
			}break;

			case 2:{
					if(LogcM_ValveControl(OnOff,numb))
					{
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Yang\",\"State\":\"OK\"}");
					}
					else
					{
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Yang\",\"State\":\"ERR\"}");
					}
					paiye_Value[0] = 0;
					paiye_Value[1] = 0;
			}break;
			case 3:{
					if(LogcM_ValveControl(OnOff,numb))
					{
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Broth\",\"State\":\"OK\"}");
					}
					else
					{
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);
							UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"Broth\",\"State\":\"ERR\"}");
					}
					BeepM_RuningSetting(1,80,10);
					paiye_Value[0] = 0;
					paiye_Value[1] = 0;
			}break;
		}		
	} 
}


//得到所有状态
#define  SETTING_HYValue  3800
void LogcM_GetAllStates(void)
{
   // VsLogcM_h_Handle.e_u_State_CH1 = HAL_GPIO_ReadPin(CH1_GPIO_Port,CH1_Pin);

    //电池插入状态(修改到 通过ADC 值进行判定)
//    VsLogcM_h_Handle.e_u_IsBattery = HAL_GPIO_ReadPin(CH2_GPIO_Port,CH2_Pin)? 0:1;


    if(HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin) == 0){        
        VsLogcM_h_Handle.e_u_C_Status = 2;    //C轴电机收回状态
    }	

    if(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) == 0){        
        VsLogcM_h_Handle.e_u_A_Status = 1;    //A轴电机上升到位置状态
    }
		
		//采样对管AD值 是否到达触发条件
		if(TsUserM_h_Flag.e_du_HYCulCal >= SETTING_HYValue)
		{
			VsLogcM_h_Handle.e_u_IsBattery  = 0;   //触发达到 算电池接入
		}else 
		{
			VsLogcM_h_Handle.e_u_IsBattery  = 1;	 //未触发达到算未接入
		}
		

    //电机运行状态
    if(VsLogcM_h_Handle.e_u_A_Action == 0 && VsLogcM_h_Handle.e_u_C_Action == 0){
        VsLogcM_h_Handle.e_u_RunStatus = 0;
    }else{
        VsLogcM_h_Handle.e_u_RunStatus = 1;
    }
}



/*******************************************************************************
*Name :            LogcM_ValveControl
*Syntax :          uint8_t LogcM_ValveControl(uint8_t Control,uint8_t valve)
*Parameters(in) :
*                  Control:0-启动、1-停止
*                  valve:1-阀1泵1、2-阀2泵2、3同时操作两个阀
*Parameters(out) : 无
*Return value :    1-成功、0失败
*Description :     注液阀控制
""Valve1"":1                  阴极排液阀     0：表示闭合      1表示开阀
""Valve2"":1                  阳极排液阀     0：表示闭合      1表示开阀
********************************************************************************/
#define  RUNTIME  1500
#define  STARTRUNTIME 3000
uint8_t LogcM_ValveControl(uint8_t Control,uint8_t valve)
{
    uint8_t ret=0;
    if(valve == 1)//阀1泵1
    {
        if(Control == 1)//打开
        {
            VsLogcM_h_Handle.e_u_Valve1Status = 1;  
						TsUserM_h_Flag.Now_Fa_Runing_type  = 1;				
					TsUserM_h_Flag.Now_Fa_CountDown = STARTRUNTIME;					
        }
        else//停止
        {
            VsLogcM_h_Handle.e_u_Valve1Status = 0; 
						TsUserM_h_Flag.Now_Fa_Runing_type  = 2;	
					TsUserM_h_Flag.Now_Fa_CountDown = RUNTIME;
        }
				
			
				TsUserM_h_Flag.Now_Fa_Type = valve;
				TsUserM_h_Flag.Now_Fa_Runing = 1;	
        ret = 1;
    }
    else if(valve == 2)//阀2泵2
    {
        if(Control == 1)//打开
        {
            VsLogcM_h_Handle.e_u_Valve2Status = 1; 
						TsUserM_h_Flag.Now_Fa_Runing_type  = 1;
					TsUserM_h_Flag.Now_Fa_CountDown = STARTRUNTIME;					
        }
        else//停止
        {
            VsLogcM_h_Handle.e_u_Valve2Status = 0;    
						TsUserM_h_Flag.Now_Fa_Runing_type  = 2;			
	TsUserM_h_Flag.Now_Fa_CountDown = RUNTIME;					
        }
			
			
				TsUserM_h_Flag.Now_Fa_Type = valve;
				TsUserM_h_Flag.Now_Fa_Runing = 1;						
        ret = 1;
    }
    else if(valve == 3)//阀1泵1、阀2泵2
    {
        if(Control == 1)//打开
        {
            VsLogcM_h_Handle.e_u_Valve1Status = 1;           					
            VsLogcM_h_Handle.e_u_Valve2Status = 1;   										
						TsUserM_h_Flag.Now_Fa_Runing_type  = 1;
					TsUserM_h_Flag.Now_Fa_CountDown = STARTRUNTIME;					
						
        }
        else//停止
        {
            VsLogcM_h_Handle.e_u_Valve1Status = 0;          					
            VsLogcM_h_Handle.e_u_Valve2Status = 0;  
						TsUserM_h_Flag.Now_Fa_Runing_type  = 2;					
						TsUserM_h_Flag.Now_Fa_CountDown = RUNTIME;
        }	
			
				TsUserM_h_Flag.Now_Fa_Type = valve;
				TsUserM_h_Flag.Now_Fa_Runing = 1;						
        ret = 1;
    }
    return ret;
}


/*******************************************************************************
*Name :            LogcM_ValveControl
*Syntax :          uint8_t LogcM_ValveControl(uint8_t Control,uint8_t valve)
*Parameters(in) :
*                  Control:0-启动、1-停止
*                  valve:1-阀1泵1、2-阀2泵2、3同时操作两个阀
*Parameters(out) : 无
*Return value :    1-成功、0失败
*Description :     注液阀控制
""Valve1"":1                  阴极排液阀     0：表示闭合      1表示开阀
""Valve2"":1                  阳极排液阀     0：表示闭合      1表示开阀
********************************************************************************/
void LogcM_ValControl(uint8_t Control,uint8_t valve)
{
    uint8_t ret=0;
    if(valve == 1)//阀1泵1
    {
        if(Control == 1)//打开
        {           
            HAL_GPIO_WritePin(PUMP_1_GPIO_Port,PUMP_1_Pin,GPIO_PIN_RESET);
            HAL_GPIO_WritePin(VALVE_1_GPIO_Port,VALVE_1_Pin,GPIO_PIN_RESET);
        }
        else//停止
        {
            
            HAL_GPIO_WritePin(PUMP_1_GPIO_Port,PUMP_1_Pin,GPIO_PIN_SET);
            HAL_GPIO_WritePin(VALVE_1_GPIO_Port,VALVE_1_Pin,GPIO_PIN_SET);
        }       
    }
    else if(valve == 2)//阀2泵2
    {
        if(Control == 1)//打开
        {          
            HAL_GPIO_WritePin(PUMP_2_GPIO_Port,PUMP_2_Pin,GPIO_PIN_RESET);
            HAL_GPIO_WritePin(VALVE_2_GPIO_Port,VALVE_2_Pin,GPIO_PIN_RESET);
        }
        else//停止
        {            
            HAL_GPIO_WritePin(PUMP_2_GPIO_Port,PUMP_2_Pin,GPIO_PIN_SET);
            HAL_GPIO_WritePin(VALVE_2_GPIO_Port,VALVE_2_Pin,GPIO_PIN_SET);
        }
       
    }
    else if(valve == 3)//阀1泵1、阀2泵2
    {
        if(Control == 1)//打开
        {
						HAL_GPIO_WritePin(PUMP_1_GPIO_Port,PUMP_1_Pin,GPIO_PIN_RESET);
            HAL_GPIO_WritePin(VALVE_1_GPIO_Port,VALVE_1_Pin,GPIO_PIN_RESET);					
            HAL_GPIO_WritePin(PUMP_2_GPIO_Port,PUMP_2_Pin,GPIO_PIN_RESET);
            HAL_GPIO_WritePin(VALVE_2_GPIO_Port,VALVE_2_Pin,GPIO_PIN_RESET);
					
            
        }
        else//停止
        {
          
            HAL_GPIO_WritePin(PUMP_1_GPIO_Port,PUMP_1_Pin,GPIO_PIN_SET);
            HAL_GPIO_WritePin(VALVE_1_GPIO_Port,VALVE_1_Pin,GPIO_PIN_SET);					
            HAL_GPIO_WritePin(PUMP_2_GPIO_Port,PUMP_2_Pin,GPIO_PIN_SET);
            HAL_GPIO_WritePin(VALVE_2_GPIO_Port,VALVE_2_Pin,GPIO_PIN_SET);
        }
  
    }
  
}

void LogcM_ValToggle(uint8_t valve)
{
	switch(valve)
	{
			case 1:
			{
				HAL_GPIO_TogglePin(PUMP_1_GPIO_Port,PUMP_1_Pin);
				HAL_GPIO_TogglePin(VALVE_1_GPIO_Port,VALVE_1_Pin);
			}break;
			case 2:{
				HAL_GPIO_TogglePin(PUMP_2_GPIO_Port,PUMP_2_Pin);
				HAL_GPIO_TogglePin(VALVE_2_GPIO_Port,VALVE_2_Pin);
			}break;
			case 3:
			{
				HAL_GPIO_TogglePin(PUMP_1_GPIO_Port,PUMP_1_Pin);
				HAL_GPIO_TogglePin(VALVE_1_GPIO_Port,VALVE_1_Pin);
				HAL_GPIO_TogglePin(PUMP_2_GPIO_Port,PUMP_2_Pin);
				HAL_GPIO_TogglePin(VALVE_2_GPIO_Port,VALVE_2_Pin);
			}break;
			default:break;
	}
}

/*******************************************************************************
*Name :            LogcM_ON_OFFControl
*Syntax :          void LogcM_ON_OFFControl(uint8_t Control)
*Parameters(in) :
*                  Control:：0-关机、1-开机
*Parameters(out) : 无
*Return value :    无
*Description :     开关机控制
********************************************************************************/
void LogcM_ON_OFFControl(uint8_t Control)
{
    if(Control == 0)
    {
        HAL_GPIO_WritePin(ON_OFF_GPIO_Port,ON_OFF_Pin,GPIO_PIN_RESET);
    }
    else if(Control == 1)
    {
        HAL_GPIO_WritePin(ON_OFF_GPIO_Port,ON_OFF_Pin,GPIO_PIN_SET);
    }
}


//关机处理
void LogcM_ShutdownDeal(void)
{
    LogcM_ON_OFFControl(0);
}





/*******************************************************************************
*Name :            LogcM_dw_Save_UserData_Direct
*Syntax :          uint32_t LogcM_dw_Save_UserData_Direct(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    0 保存成功，非零是错误码
*Description :     保存用户数据
********************************************************************************/
uint32_t LogcM_dw_Save_UserData_Direct(void)
{
    uint32_t WriteDataSize = sizeof(VsLogcM_h_UserHandle);
    uint8_t InData[WriteDataSize];

    VsLogcM_h_UserHandle.e_u_Flag = 0x45;

    memcpy(InData,&VsLogcM_h_UserHandle,WriteDataSize);//把要保存的数据放入 InData 数组

    return pcM_FlashWrite_Bit8(LOGCM_SAVEHANDLE_SAVE_ADDRESS,InData,WriteDataSize);//保存数据
}



/*******************************************************************************
*Name :            LogcM_ContinuousTransmission
*Syntax :          void LogcM_ContinuousTransmission(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    
*Description :     打印数据反馈
********************************************************************************/
void LogcM_ContinuousTransmission(void)
{
	static uint8_t LeRtcM_u_OldSeccend =0;
	static uint8_t Le_CountUp = 0;
	if(Accinfp == 1)
	{
		UartM_HY_Printf("{\"Dvc\":\"Slave\",\"Res\":\"info\",\"Vol\":%d,\"IsBat\":%d,\"MRun\":%d,\"Axle_C\":%d,\"Axle_A\":%d,\"Valve1\":%d,\"Valve2\":%d,\"TVol\":%d}",
		(uint16_t)TsUserM_h_Flag.e_du_In_12V_Voltage*10,
		VsLogcM_h_Handle.e_u_InputBattery,//HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin)?0:1,//VsLogcM_h_Handle.e_u_IsBattery,
		VsLogcM_h_Handle.e_u_RunStatus,
		VsLogcM_h_Handle.e_u_C_Status,
		VsLogcM_h_Handle.e_u_A_Status,
		VsLogcM_h_Handle.e_u_Valve1Status,
		VsLogcM_h_Handle.e_u_Valve2Status,
		TsUserM_h_Flag.ADC_Integer_Value[0]);
		
		Accinfp = 0;
		Le_CountUp= 0;
		if(!HAL_GPIO_ReadPin(ON_OFF_GPIO_Port,ON_OFF_Pin))
		{
			 LogcM_ON_OFFControl(1);
		}
	}
	else 
	{
		if(LeRtcM_u_OldSeccend!= Nowtime.Seconds)
		{		
			if(Le_CountUp < 5 )
			{
				Le_CountUp ++;
			}
			else
			{
				Le_CountUp = 0;
				
				LogcM_ON_OFFControl(0); 			//置位
			}
			LeRtcM_u_OldSeccend = Nowtime.Seconds;
		}
	}
}






/*******************************************************************************
*Name :            PutIn_Battry
*Syntax :          void PutIn_Battry(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    
*Description :     放入电池
********************************************************************************/
uint8_t Set_PutInMux  = 0;   //错误互斥标志
void PutIn_Battry(void)
{
	static uint16_t Count_Keep_ = 0;
	static uint16_t Count = 0;
	static uint8_t Setp = 0; 		
	
	if((VsLogcM_h_Handle.e_u_InputBattery == 0)&&(VsLogcM_h_Handle.e_u_ExitBatteryCmd!=1)) //电池未放入状态
	{
		switch(Setp)
		{
			case 0:{
				
			 if(VsLogcM_h_Handle.e_u_IsBattery == 1)
			 {									 
					if(Set_PutInMux == 0)
					{							 
						if(Count_Keep_<800) //等待放置时间
						{   
									Count_Keep_++;
						}
						else
						{
								 Setp++;
								 Count_Keep_ = 0;					
						}					
					}
					else
					{				
						if(Count_Keep_ >0) Count_Keep_ = 0; 	//循环等待							
					}
			 }
			 else
			 {
				 	if(Count_Keep_ >0) Count_Keep_ = 0; 	//循环等待		
					if(Set_PutInMux == 1) Set_PutInMux = 0;
				  if(Setp> 0) Setp = 0;
			 }
			 
			}break;
			
			case 1:{				
					if(HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin)!= 0){
						if(Count_Keep_<8000)
						{
							Count_Keep_++;
							if(Count_Keep_ == 20)
							{																	
								LogcM_SetMotor_C_Action(LogcM_EM42_C_BACK); //C轴移动
							}							
						}
						else
						{														
							MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);						//执行电机停止 
							Setp= 0;
							Count_Keep_ = 0;
							Set_PutInMux = 1;
						}	
					}
					else   //到达进入下一步
					{
								Setp ++;	
								Count = 2000;							
								Count_Keep_ = 0;				
								MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);						//执行电机停止 																			
					}
			}break;
			
			case 2:{
				if(Count>0)
				{
					Count --;
				}
				else
				{
						if(VsLogcM_h_Handle.e_u_A_Status!=1)
						{
							if(Count_Keep_<10000)
							{
								Count_Keep_++;
								if(Count_Keep_ == 200)
								{
									BeepM_RuningSetting(1,80,10);
									LogcM_SetMotorActionExecution(1);   //移动A轴 上移
								}
							}
							else
							{
								Setp = 0;
								Set_PutInMux = 1;							
								Count_Keep_ = 0;
								BeepM_RuningSetting(1,80,10);
								LogcM_Motor_A_Stop(); //停止28
							}					
						}
						else
						{				
							LogcM_Motor_A_Stop(); //停止28							
							Setp++;
							
							Count_Keep_ = 0;							
							
							Count= 500;
					
						}
			 }
			}break;			
			
			case 3:{
				if(Count>0)
				{
					Count --;
				}
				else
				{
					if(VsLogcM_h_Handle.e_u_A_Status==1)
					{
					  if(LogcM_Motor_A_Run(0,400) == 1	) 
						{
							Setp++;
							Count_Keep_ = 0;
							Count = 800;							
						}
						
					}
			
				}
				
			}break;
			
			case 4:{
				if(Count>0)
				{
					Count --;
				}
				else
				{				
          Setp= 0;					
					VsLogcM_h_Handle.e_u_InputBattery = 1;  //电池等于1
					BeepM_RuningSetting(2,100,80);
				}
			}break;
		}
	}
}	


/*******************************************************************************
*Name :            PutOut_Battry
*Syntax :          void PutOut_Battry(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    
*Description :     退出电池
********************************************************************************/
void PutOut_Battry(void)
{
	static uint16_t Count_Keep_ = 0; 
	static uint8_t Setp = 0; 	
	static uint16_t count = 0;
	if(VsLogcM_h_Handle.e_u_ExitBatteryCmd == 1)  //退出电池命令标志位
	{
		switch(Setp)
		{
			case 0:{
				if(VsLogcM_h_Handle.e_u_A_Status!=2)
				{
					if(Count_Keep_<10000)
					{
						Count_Keep_++;
						if(Count_Keep_ == 200)
						{
							LogcM_SetMotorActionExecution(2);   //移动A轴 下移动
						}
					}
					else
					{
						Setp = 0;										
						Count_Keep_ = 0;
						VsLogcM_h_Handle.e_u_ExitBatteryCmd = 0;
						LogcM_Motor_A_Stop(); //停止28
					}
				}
				else
				{
					Setp++;
					Count_Keep_ = 0;
					count = 800;
					BeepM_RuningSetting(1,80,10);
					//LogcM_Motor_A_Stop(); //停止28					
				}
			}break;
			
			case 1:{  //退出C轴
//				if(VsLogcM_h_Handle.e_u_IsBattery == 1)   //如果 不需要判定电池超出对管 可以注释掉
//				{		
					if(count>0)
					{
						count--;
					}
					else
					{
						if(Count_Keep_<2000)
						{
								Count_Keep_++;
								if(Count_Keep_ == 200){
									LogcM_SetMotor_C_Action(LogcM_EM42_C_FRONT); //C轴移动
									VsLogcM_h_Handle.e_u_InputBattery = 0;
								}
						}
						else
						{
								Count_Keep_ = 0;
								Setp = 0;	
								VsLogcM_h_Handle.e_u_ExitBatteryCmd = 0;
								MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);						//执行电机停止 
								VsLogcM_h_Handle.e_u_InputBattery = 0;  //电池等于0
								Set_PutInMux = 1;
						}
					}
//				}
//				else  ///////////最终目的停下来
//				{
//					Count_Keep_ = 0;
//					Setp = 0;	
//					VsLogcM_h_Handle.e_u_ExitBatteryCmd = 0;
//					MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);						//执行电机停止 
//					VsLogcM_h_Handle.e_u_InputBattery = 0;  //电池等于0					
//				}
			}break;			
		}
	}
	else
	{
		Count_Keep_ = 0;
		Setp = 0;	
		count = 0;
	}
}


/*******************************************************************************
*Name :            Battry_Main
*Syntax :          void Battry_Main(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    
*Description :     退出电池
********************************************************************************/
void Battry_Main(void)
{
		PutIn_Battry();     //放入电池判定
		PutOut_Battry();		//退出电池判定
}


