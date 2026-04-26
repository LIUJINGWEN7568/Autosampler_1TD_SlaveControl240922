/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          M_File_Flag.c
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       处理全局参数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#include "M_File_Flag.h"

TsOtherM_h_bits sys_tim;

RTC_DateTypeDef Nowdate;   //获取日期结构体
RTC_TimeTypeDef Nowtime;   //获取时间结构体

TsUserM_Flag TsUserM_h_Flag;  //板载2路ADC

BeepM_Flag BeepM;   			//蜂鸣器


/* Private typedef end--------------------------------------------------------*/
void DelayM_us(uint32_t value)
{
		uint32_t  value1  =  value*63;
		while(value1--);
}

void DelayM_ms(uint16_t ms)
{
		DelayM_us(ms * 1000);
}


/*******************************************************************************
*Name :            FlagM_Init
*Syntax :          void FlagM_Init(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     系统初始化
********************************************************************************/
void FlagM_Init(void)
{
		//ADS_Init();  		 		//ADC1246初始化
					
    BeepM.RunType = 0;  //初始化蜂鸣器
    BeepM_Init(&BeepM);
	  BeepM_RuningSetting(2,200,150);   		
	
		//MoDrvM_init();		   
    VsLogcM_h_Handle.e_dw_MotorRetTimeOut = 1000;//电机反馈超时时长，毫秒
    VsLogcM_h_Handle.e_dw_MotorRiseTimeOut = 10000;//电机上升(收回)超时时长，毫秒  

		//C轴电机相关
    VsLogcM_h_Handle.e_dw_C_Time = 1500;//C轴前移时长,毫秒
    VsLogcM_h_Handle.e_wd_C_OutTime = 3800;//C轴收回超时时长,毫秒
		
    /* 读取用户信息*/
    {
        uint32_t ReadDataSize2 = sizeof(VsLogcM_h_UserHandle);
        uint8_t outdata2[ReadDataSize2];
			
        TsLogcM_h_UserHandle ttVsLogcM_h_UserHandle;//临时用户数据结构句柄
        pcM_FlashRead_Bit8(LOGCM_SAVEHANDLE_SAVE_ADDRESS,outdata2,ReadDataSize2);//从Flash读取8位的数据
        memcpy(&ttVsLogcM_h_UserHandle,outdata2,ReadDataSize2);//把读取的数据放到 VsLogcM_h_UserHandle 中

        if(ttVsLogcM_h_UserHandle.e_u_Flag == 0x45)//从Flash中读取数据，读取成功
        {
            memcpy(&VsLogcM_h_UserHandle,outdata2,ReadDataSize2);//把读取的数据放到 VsLogcM_h_UserHandle 中
					
            if(VsLogcM_h_UserHandle.e_u_SaveFlag_A_pulse == 0)
            {   //没有存储
                VsLogcM_h_UserHandle.e_dw_A_pulse = 0;
            }
        }
        else
        {
            memset(&VsLogcM_h_UserHandle,0,sizeof(VsLogcM_h_UserHandle));
        }
    }
		
		//开机位置判定
	  if(HAL_GPIO_ReadPin(CH4_GPIO_Port,CH4_Pin) == 0){        
        VsLogcM_h_Handle.e_u_C_Status = 2; //C轴电机收回状态
    }else{
			 VsLogcM_h_Handle.e_u_C_Status = 1;  //C轴伸出状态
		}
    if(HAL_GPIO_ReadPin(CH3_GPIO_Port,CH3_Pin) == 0){
        VsLogcM_h_Handle.e_u_A_Status = 1;  //A轴电机收回状态
    }else{
			 VsLogcM_h_Handle.e_u_A_Status = 2;		//A轴电机下降状态
		}		
	
		if((VsLogcM_h_Handle.e_u_A_Status == 1)&&( VsLogcM_h_Handle.e_u_C_Status == 2))
		{
			VsLogcM_h_Handle.e_u_InputBattery = 1;
		}
		
}


/*******************************************************************************
*Name :            OtherM_System_LED_Drive
*Syntax :          void OtherM_System_LED_Drive(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     系统LED
********************************************************************************/
void FlagM_System_LED_Drive(void)
{
	 static uint8_t count = 0;
	 if(++count>10){
	 	 HAL_GPIO_TogglePin(STM32_LED_GPIO_Port, STM32_LED_Pin);  		//LED 闪烁
	 	 count = 0;
	 }
}


/*******************************************************************************
*Name :            BeepM_Dispatch
*Syntax :          void BeepM_Dispatch(uint8_t  StartStop)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     蜂鸣器用户接口
********************************************************************************/
void BeepM_Dispatch(uint8_t  StartStop)
{
    if(StartStop)
    {
        HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    }
    else
    {
        HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    }
}


/*******************************************************************************
Name           	 :FlagM_AdcReadValue
Syntax           :void FlagM_AdcReadValue(void)
Parameters(in)   :None              :-
Parameters(out)  :None              :-
Return value     :-                 :-
Description      :读取板载2路ADC的值
|******************************************************************************/
__IO float VeAdcM_f_ConvertedValueLocal[2];
void FlagM_AdcReadValue(void)
{
    float LeAdcM_f_VoltageInValue1 = 0,   //外部供电
          LeAdcM_f_VoltageInValue2 = 0;   //过电阻电压
    static uint16_t LeAdcM_w_get_average_data = 0;
    static float VaAdcM_f_R1value[15] = {0};
    static float VaAdcM_f_R2value[15] = {0};
				
    //处理DMA  读取到的值
    VeAdcM_f_ConvertedValueLocal[0] =(float)TsUserM_h_Flag.e_dw_ADC_ConvertedValue[2]*3/4096;   // 电流电压计算
    VeAdcM_f_ConvertedValueLocal[1] =(float)TsUserM_h_Flag.e_dw_ADC_ConvertedValue[1]*3*6/4096;   // 外部电源电压

    //得到电压
    if(LeAdcM_w_get_average_data<15)   //圆形fifo
    {
        VaAdcM_f_R1value[LeAdcM_w_get_average_data] = VeAdcM_f_ConvertedValueLocal[0];
        VaAdcM_f_R2value[LeAdcM_w_get_average_data] = VeAdcM_f_ConvertedValueLocal[1];
        LeAdcM_w_get_average_data++;
    }
    else
    {
        LeAdcM_w_get_average_data = 0;
    }
    for(int i=0; i<15; i++)
    {
        LeAdcM_f_VoltageInValue1+=VaAdcM_f_R1value[i];
        LeAdcM_f_VoltageInValue2+=VaAdcM_f_R2value[i];
    }

    //获取对应的值
    TsUserM_h_Flag.e_du_In_12V_Voltage =  LeAdcM_f_VoltageInValue2/15;
    TsUserM_h_Flag.e_du_IN_Current = LeAdcM_f_VoltageInValue1/15/20/0.1*1000;// 等于 LeAdcM_f_VoltageInValue1/30/20/0.05*1000;

    LeAdcM_f_VoltageInValue1= 0;
    LeAdcM_f_VoltageInValue2 =0;
}



void  FlagM_AdcReadHY_DuiValue(void)
{
	static uint32_t  HY_CulCalValue[3] = {0};
	static uint32_t  VaerAgeValue = 0;
	static uint8_t count = 0;	
	//得到电压
	if(count<3)   //圆形fifo
	{
		HY_CulCalValue[count++] = TsUserM_h_Flag.e_dw_ADC_ConvertedValue[0];
	}
	else
	{
		count = 0;
		HY_CulCalValue[count++] = TsUserM_h_Flag.e_dw_ADC_ConvertedValue[0];   //0的时候再次采集
	}
	
	for(int i=0; i<3; i++)
	{
		VaerAgeValue+= HY_CulCalValue[i];
	}
	TsUserM_h_Flag.e_du_HYCulCal = VaerAgeValue /3;
	
	VaerAgeValue = 0;
}


/*******************************************************************************
Name           	 :fputc
Syntax           :int fputc(int ch, FILE *f)
Parameters(in)   :None              :-
Parameters(out)  :None              :-
Return value     :-                 :-
Description      :红外串口
|******************************************************************************/
//int fputc(int ch, FILE * stream)
//{
//  static uint16_t delayUtil =0; 
//	HAL_IRDA_Transmit(&hirda1, (unsigned char *)&ch, 1, 0xffff); 
//	while(__HAL_IRDA_GET_FLAG(&hirda1,UART_FLAG_TC)!=SET){	
//		if(++delayUtil>10000)
//		{			
//			DelayM_ms(5);
//			delayUtil = 0;
//			break;
//		}		
//	}
//  return ch;
//}
#define USART_TXBUFF_SIZE   150                                 //定义串口发送缓冲区大小 256字节
__align(8) char usart_HY_txBuff[USART_TXBUFF_SIZE];                //字节对齐缓冲区
void UartM_HY_Printf (char *fmt,...)
{
	uint16_t count = 0;	
  uint32_t length;
  va_list ap;
  va_start(ap,fmt);
  vsprintf(usart_HY_txBuff,fmt,ap);
  va_end(ap);
  length=strlen((const char*)usart_HY_txBuff);			
	HAL_IRDA_Transmit(&hirda1, (unsigned char *)&usart_HY_txBuff, length, 0xFFFF); 
		while(__HAL_IRDA_GET_FLAG(&hirda1,UART_FLAG_TC)!=SET){
		DelayM_ms(1);
		if(++count>10000)
		{
			break;
		}		
	};		
}

