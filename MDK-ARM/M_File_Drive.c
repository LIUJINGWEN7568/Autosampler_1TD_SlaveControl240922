/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          M_File_Flag.c
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       处理全局参数
*History  :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#include "M_File_Drive.h"

//设置电机状态，
//电机状态为0时才能设置，否则
//返回 0错误,1正确
//A轴动作，0-空闲、1降下、2收回、3精准控制、4一直转、5停止
uint8_t LogcM_SetMotorActionExecution(uint8_t Action)
{
    if(VsLogcM_h_Handle.e_u_A_Action == 0)
    {
        VsLogcM_h_Handle.e_u_A_Action = Action;
        return 1;
    }
    return 0;
}



/*******************************************************************************
*Name :            LogcM_Motor_A_Down
*Syntax :          uint8_t LogcM_Motor_A_Down(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机A 下降
********************************************************************************/
uint8_t LogcM_Motor_A_Down(void)
{
    static uint8_t Step=0;
    uint8_t ret=0;
    switch(Step)
    {
			//电机完成下降动作
			case 0:{
				if(VsLogcM_h_Handle.e_u_A_Status != 2)   //判定如果位置不在下降位置
				{
					 //打开使能 
					 MOTOR_EN(1);
					 //开启设置方向
					 MOTOR_DIR(1);							
					 Step++;
				}
				else
				{
					ret = 1;
				}
			}break;
			case 1:{
				//设置好步数
			  VsLogcM_h_Handle.e_dw_MotorRunCount = VsLogcM_h_UserHandle.e_dw_A_pulse*2;				
				//使能运行电机	
				VsLogcM_h_Handle.e_u_Motor_RunState = 1;
				Step++;			
			}break;
			
			case 2:{
				if(VsLogcM_h_Handle.e_u_Motor_RunState == 0)
				{									
					ret = 1;
					Step = 0;
				}
			}break;
		}
    return ret;
}



/*******************************************************************************
*Name :            LogcM_Motor_A_Up
*Syntax :          uint8_t LogcM_Motor_A_Up(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机A 收回
********************************************************************************/
uint8_t LogcM_Motor_A_Up(void)
{
    static uint8_t Step=0;
    static uint32_t oldTmie=0;
    uint8_t ret=0;
    switch(Step)
    {
			case 0:{
			 //电机完成上升动作
			 	if(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) != 0)  //判定如果位置不在下降位置
				{
					 //打开使能 
					 MOTOR_EN(1);
					 //开启设置方向
					 MOTOR_DIR(0);							
					 Step++;
				}
				else
				{
					ret = 1;
				}
			}break;
				
			case 1:{
				//设置好步数
			  VsLogcM_h_Handle.e_dw_MotorRunCount = 8000;	
				//使能运行电机	
				VsLogcM_h_Handle.e_u_Motor_RunState = 1;			
				Step++;							
			}break;
				
			case 2:{  //向上开				
				if((VsLogcM_h_Handle.e_u_Motor_RunState!=1)||(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) == 0))
				{
					  ret = 1;
					  if(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) == 0)  //清理掉保存数据
						{
							if(VsLogcM_h_Handle.e_dw_RecordPulse>0)
							{
								VsLogcM_h_Handle.e_dw_RecordPulse = 0;
							}
						}
					 VsLogcM_h_Handle.e_dw_MotorRunCount= 0;
					 Step = 0;
				}
			}break;						
    }
    return ret;
}






uint8_t LogcM_Motor_A_Run(uint8_t Dir,uint16_t Count)
{
    static uint8_t Step=0;
   // static uint32_t oldTmie=0;
    uint8_t ret=0;
    switch(Step)
    {
			case 0:{
			 //打开使能 
			 MOTOR_EN(1);
			 //开启设置方向
			 MOTOR_DIR(Dir);							
				//设置好步数
			  VsLogcM_h_Handle.e_dw_MotorRunCount = Count*2;	
				//使能运行电机	
				VsLogcM_h_Handle.e_u_Motor_RunState = 1;			
				Step++;							
			}break;
				
			case 1:{  //向上开
				if(VsLogcM_h_Handle.e_u_Motor_RunState==0)
				{
					 ret = 1;					 
					 Step= 0;
					 MOTOR_EN(0); 
				}
			}break;						
    }
    return ret;
}




/*******************************************************************************
*Name :            LogicM_Motor_A_Counter
*Syntax :          uint8_t LogicM_Motor_A_Counter(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    
*Description :     计数驱动处理
********************************************************************************/
void LogicM_Motor_A_Counter(void)
{
	if(VsLogcM_h_Handle.e_u_Motor_RunState == 1)
	{
		if(VsLogcM_h_Handle.e_dw_MotorRunCount>0)
		{
			VsLogcM_h_Handle.e_dw_MotorRunCount --;		
			HAL_GPIO_TogglePin(STEP_GPIO_Port, STEP_Pin);
		}
		else
		{
			MOTOR_STEP(0);
			VsLogcM_h_Handle.e_u_Motor_RunState = 0;
		}		
	}
	else  //立即停止
	{
		MOTOR_STEP(0);
	}
}

/*******************************************************************************
*Name :            LogcM_Motor_A_ControlAccurate
*Syntax :          uint8_t LogcM_Motor_A_ControlAccurate(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机A 精准控制
********************************************************************************/
uint8_t LogcM_Motor_A_ControlAccurate(void)
{    
    uint8_t ret=0;	
	
	  if(LogcM_Motor_A_Run(VsLogcM_h_Handle.e_u_cmd-1,VsLogcM_h_Handle.e_dw_A_pulse))
		{
			if(VsLogcM_h_Handle.e_u_cmd ==1)
		 {			  
				 //记录移动的脉冲数
				 VsLogcM_h_Handle.e_dw_RecordPulse -= VsLogcM_h_Handle.e_dw_A_pulse;

		 }
		 else if(VsLogcM_h_Handle.e_u_cmd == 2)
		 {				
				 //记录移动的脉冲数
				 VsLogcM_h_Handle.e_dw_RecordPulse += VsLogcM_h_Handle.e_dw_A_pulse;
		 }
		 ret = 1;
		}		
    return ret;
}




/*******************************************************************************
*Name :            LogcM_Motor_A_Stop
*Syntax :          uint8_t LogcM_Motor_A_Stop(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机A 停止
********************************************************************************/
uint8_t LogcM_Motor_A_Stop(void)
{
		VsLogcM_h_Handle.e_dw_MotorRunCount = 0;
		VsLogcM_h_Handle.e_u_Motor_RunState = 0;
		MOTOR_EN(0);
}



//28电机动作执行
void LogcM_MotorActionExecution(void)
{
    uint8_t ret=0;
    if(VsLogcM_h_Handle.e_u_A_Action == 0)//空闲
    {
        return ;
    }
    else if(VsLogcM_h_Handle.e_u_A_Action == 1)//动作为收回
    {
        ret = LogcM_Motor_A_Up();
        switch(ret)
        {
					case 0:
						break;
					case 1:
					{ 
						VsLogcM_h_Handle.e_u_A_Action = 0;
						MOTOR_EN(0);
					}break;
					case 2:            
					{							
						VsLogcM_h_Handle.e_u_A_Action = 0;
						MOTOR_EN(0);
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME); 							
					}break;
        }
    }
		else if(VsLogcM_h_Handle.e_u_A_Action == 2)//下降
    {
        ret = LogcM_Motor_A_Down();
        switch(ret)
        {
        case 0:
            break;
        case 1:{
            VsLogcM_h_Handle.e_u_A_Action = 0;
						VsLogcM_h_Handle.e_u_A_Status = 2;
					  MOTOR_EN(0);
				}break;
        case 2:{
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);            
            VsLogcM_h_Handle.e_u_A_Action = 0;
						MOTOR_EN(0);
            }break;
        }
    }
    else if(VsLogcM_h_Handle.e_u_A_Action == 3)//精准控制
    {			
        ret = LogcM_Motor_A_ControlAccurate();
        switch(ret)
        {
        case 0:
            break;
        case 1:
					{
            VsLogcM_h_Handle.e_u_A_Action = 0;    
	
					}break;
        case 2:
					{
            VsLogcM_h_Handle.e_u_A_Action = 0;            
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);                
            
					}break;
        }
    }
}




/*******************************************************************************/

/*******************************************************************************/
/*																	C 轴控制																		 */			
/*******************************************************************************/

/*******************************************************************************/


/*******************************************************************************
*Name :            MoDrvM_Motor_C_FRONT
*Syntax :          uint8_t MoDrvM_Motor_C_FRONT(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机C 前移
********************************************************************************/
uint8_t MoDrvM_Motor_C_FRONT(void)
{
    static uint8_t step=0;
	  static uint8_t mux_do = 0;
    uint8_t ret=0;
    switch(step)
    {
			case 0:{				
//					if(VsLogcM_h_Handle.e_u_C_Status == 2)//位置是缩回点 电池在位
//					{       	
						  HAL_Delay(10);
							MoDrvM_Motor1_Drive(LogcM_EM42_C_FRONT);//执行电机前移						
							TsUserM_h_Flag.MotorC_CountDown = VsLogcM_h_Handle.e_dw_C_Time;//点击前移计时					
				
							if(VsLogcM_h_Handle.e_u_IsBattery == 1){								
								 //可以不用管正常模式
								mux_do = 0;
							}
							else //当前电池装反 退出步骤
							{
								mux_do = 1;
							}		
							step=1;
//					}else{
//							ret=2;
//							step=0;
//					}
			}break;
		
			case 1:
			{
					if(TsUserM_h_Flag.MotorC_CountDown>0)
					{
						TsUserM_h_Flag.MotorC_CountDown--;	
							if(mux_do == 0)
							{
								if(VsLogcM_h_Handle.e_u_IsBattery == 0){								
									MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);//执行电机停止
									VsLogcM_h_Handle.e_u_C_Status = 1;
									TsUserM_h_Flag.MotorC_CountDown = 0;
									ret=1;				
									step=0;								
								}
							}
					
						//}
					}
					else  //时间到达停止 
					{			
//						if(HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin) == 0){   //位置没有改
//							MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);						//执行电机停止
//							VsLogcM_h_Handle.e_u_C_Status = 1;
//							step=0;
//							ret=2;
//						}
//						else
//						{
							MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);//执行电机停止
							VsLogcM_h_Handle.e_u_C_Status = 1;
							step=0;
							ret=1;		
							mux_do  = 0;
						//}
					}
			 }break;
    }
    return ret;
}



/*******************************************************************************
*Name :            LogcM_Motor_C_BACK
*Syntax :          uint8_t LogcM_Motor_C_BACK(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机C 收回
********************************************************************************/
uint8_t LogcM_Motor_C_BACK(void)
{
    static uint8_t  step=0;   
    uint8_t ret=0;   							//反馈数据结果
    switch(step)
    {
			case 0:
					//位置不是回收 并且 电池在线
					if(VsLogcM_h_Handle.e_u_C_Status != 2 && VsLogcM_h_Handle.e_u_IsBattery == 1)//位置不是收回
					{
							VsLogcM_h_Handle.e_u_C_Status = 0;
							MoDrvM_Motor1_Drive(LogcM_EM42_C_BACK);//执行电机收回		
							TsUserM_h_Flag.MotorC_CountDown =  VsLogcM_h_Handle.e_wd_C_OutTime; 
							step=1;																 //发送指令进入下一个步骤
					}else{
							ret=2;
							step=0;
					}
					break;
			case 1:
					//位置到达
					if(VsLogcM_h_Handle.e_u_C_Status == 2)//位置是收回
					{
							MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);//执行电机停止
							TsUserM_h_Flag.MotorC_CountDown = 0;   //计数停止
							step=0;
							ret=1;
					}
					else  //运行超时
					{
							if(TsUserM_h_Flag.MotorC_CountDown > 0)
							{
								 TsUserM_h_Flag.MotorC_CountDown--;								 
							}else{
									MoDrvM_Motor1_Drive(LogcM_EM42_C_STOP);//执行电机停止
									
									step=0;
									ret=2;
							}
					}
					break;	
    }
    return ret;
}


/*******************************************************************************
*Name :            LogcM_SetMotor_C_Action
*Syntax :          uint8_t LogcM_SetMotor_C_Action(uint8_t Action)
*Parameters(in) :
*Parameters(out): 无
*Return value   : 0-正常、1完成、2错误
*Description    : //设置电机C状态，
									//电机状态为0时才能设置，
									//返回 0错误,1正确
********************************************************************************/
uint8_t LogcM_SetMotor_C_Action(uint8_t Action)
{
    if(VsLogcM_h_Handle.e_u_C_Action == 0)
    {
        VsLogcM_h_Handle.e_u_C_Action = Action;
        return 1;
    }
    return 0;
}


/*******************************************************************************
*Name :            LogcM_Motor_C_Controls
*Syntax :          uint8_t LogcM_Motor_C_Control(void)
*Parameters(in) :
*Parameters(out) : 无
*Return value :    0-正常、1完成、2错误
*Description :     电机C 控制
********************************************************************************/
void LogcM_Motor_C_Control(void)
{
	uint8_t ret=0;
	if(VsLogcM_h_Handle.e_u_C_Action == LogcM_EM42_C_BACK)    				//如果电机等于缩进
	{		
		ret = LogcM_Motor_C_BACK();
		switch(ret)
		{
			case 0:
					break;
			case 1:{						
						VsLogcM_h_Handle.e_u_C_Action = 0;
					}break;
			
			case 2:{							
						BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);						
						VsLogcM_h_Handle.e_u_C_Action = 1;						
						//LogcM_SetMotor_C_Action(LogcM_EM42_C_FRONT);
					}break;
		 }
	}
	else if(VsLogcM_h_Handle.e_u_C_Action == LogcM_EM42_C_FRONT)
	{
		ret = MoDrvM_Motor_C_FRONT();
		switch(ret)
		{
		case 0:
				break;
		case 1:						
				VsLogcM_h_Handle.e_u_C_Action = 0;
				break;
		case 2:{
				BeepM_RuningSetting(LERUNTIMES_ALARM,LEKEEPOUTTIME,LESTOPTIME);							
				VsLogcM_h_Handle.e_u_C_Action = 0;
				}break;
		}
	}
}

