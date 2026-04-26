/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          AD1246.c
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       ADS1246驱动
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#include "AD1246.h"

#define ADC_DATA_LEN 16

uint8_t ADS_BUFF[ADC_DATA_LEN] = {0};

struct ADC_DTAT_REG ADC_Data;

/*******************************************************************************
*Name :            ADS_WR_Byte
*Syntax :          void LogicM_Deal_Uart_Main(void)
*Parameters(in) :  无
*Parameters(out) : 无
*Return value :    无
*Description :     模拟SPI方式
********************************************************************************/
//uint8_t ADS_WR_Byte(uint8_t wdata){
//	uint8_t i,rdata = 0;
//	for(i=0;i<8;i++){
//		//SCLK = 1;
//		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);	
//		if(wdata&0x80)
//		{
//		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
//		}
//		else
//		{		  
//			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);
//		}
//		rdata <<= 1;
//		 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
//		wdata <<= 1;
//		if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14))rdata |= 1;
//	}
//	return rdata;
//}




void CS(uint8_t state)
{
	if(state)
		HAL_GPIO_WritePin(CS1_GPIO_Port,CS1_Pin, GPIO_PIN_SET);
		else
			HAL_GPIO_WritePin(CS1_GPIO_Port,CS1_Pin, GPIO_PIN_RESET);
}

/*******************************************************************************
Name            :ADS_WR_Byte
Syntax          :uint8_t ADS_WR_Byte(uint8_t wdata)
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:SPI 读写
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/06/11
|******************************************************************************/
uint8_t ADS_WR_Byte(uint8_t wdata){
	
	uint8_t Rdata = 0;
	HAL_SPI_TransmitReceive(&hspi2,&wdata,&Rdata,1,0xffff);
	return Rdata;
}


/*******************************************************************************
Name            :ADS1246_ReadReg
Syntax          :void ADS1246_ReadReg(uint8_t RegAddr,uint8_t* Buffer,uint8_t Length) 
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:ADS1246读取 寄存器
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/06/11
|******************************************************************************/
void ADS1246_ReadReg(uint8_t RegAddr,uint8_t* Buffer,uint8_t Length)  
{
		uint8_t Cmd[2],i;
		Cmd[0]=ADC_CMD_RREG|RegAddr;  
		Cmd[1]=Length-1; 
		ADS_WR_Byte(Cmd[0]);
		ADS_WR_Byte(Cmd[1]);
		for(i=0;i<Length;i++){
			*Buffer = ADS_WR_Byte(ADC_CMD_NOP);
			Buffer++;
		}
}


/*******************************************************************************
Name            :ADS1246_WriteReg
Syntax          :void ADS1246_WriteReg(uint8_t RegAddr,uint8_t* Buffer,uint8_t Length)  
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:ADS1246读取 寄存器
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/06/11
|******************************************************************************/
void ADS1246_WriteReg(uint8_t RegAddr,uint8_t* Buffer,uint8_t Length)  
{  
    uint8_t Cmd[2],i;  
    Cmd[0]=ADC_CMD_WREG|RegAddr;  
    Cmd[1]=Length-1;  
    ADS_WR_Byte(Cmd[0]);
		ADS_WR_Byte(Cmd[1]);
		for(i=0;i<Length;i++){
			ADS_WR_Byte(*Buffer);
			Buffer++;
		}   
}  



/*******************************************************************************
Name            :ADS1246_WaitBusy
Syntax          :void ADS1246_WriteReg(uint8_t RegAddr,uint8_t* Buffer,uint8_t Length)  
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:ADS1246读取 寄存器
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/06/11
|******************************************************************************/
//2s超时等待
uint8_t ADS1246_WaitBusy(void){
    uint16_t i = 0;
    i=0;  
    while(DRDY()==GPIO_PIN_SET){				
        DelayM_ms(10);
        i++; 
				if(i>200)
					return 1;  
    }
    return 0;  
}  



void ChangeMUX(uint8_t temp){
		ADS_BUFF[0] = temp&0x03;
		ADS1246_WriteReg(ADC_REG_MUX,ADS_BUFF,1);
}



float GetTemp(uint32_t Temp){
	long long temp = Temp;
	float temp0;
	temp *= 50000000;
	temp /= 0xFFFFFF;
	temp -= 26180000;
	temp0 = (long double)temp / 4050;
	temp0 += 25.0;
	return temp0;
}	


uint8_t ADS_Init(void){
	
	uint8_t temp = 0;
	//硬件复位
	//RESET1(0);
	//START(0);	
	HAL_GPIO_WritePin(START1_GPIO_Port,START1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(RESET1_GPIO_Port,RESET1_Pin, GPIO_PIN_RESET);
	DelayM_ms(40);
	
	
	HAL_GPIO_WritePin(RESET1_GPIO_Port,RESET1_Pin, GPIO_PIN_SET);
	DelayM_ms(10);	
	HAL_GPIO_WritePin(START1_GPIO_Port,START1_Pin, GPIO_PIN_SET);
	DelayM_ms(30);

	//配置增益
	CS(0);
	//ADS_WR_Byte(ADC_CMD_RESET);   
	DelayM_ms(10);

	ADS_BUFF[0] = ADC_GAIN_4|ADC_SPS_320;
	ADS1246_WriteReg(ADC_REG_SYS0,ADS_BUFF,1);

	//较准ADC
	ChangeMUX(MUX_NORMAL);								//正常模式
	ADS_WR_Byte(ADC_CMD_SELFOCAL);    	 	//自校准
	if(ADS1246_WaitBusy()){};

	ChangeMUX(MUX_SHUT_MIDD);						  //输入断开，连接到1/2 VCC
	ADS_WR_Byte(ADC_CMD_SYSOCAL);       	// 系统偏移校准
	if(ADS1246_WaitBusy()){};

	ChangeMUX(MUX_FULL_SCALE); 					  //连接到VREF（full-scale）
	ADS_WR_Byte(ADC_CMD_SYSGCAL);      		// 系统增益校准
	if(ADS1246_WaitBusy()){};
	
  ADS_BUFF[0]=0x08;  
  ADS1246_WriteReg(ADC_REG_ID,ADS_BUFF,1);                //DOUT兼容DRDY引脚        
	ADS_BUFF[0]=ADC_CMD_NOP;  
  ADS1246_ReadReg(ADC_REG_ID,ADS_BUFF,1);                 //读取器件ID 
	ADC_Data.ID = ADS_BUFF[0]&0xF0;
		
	CS(1);
	
		
	DelayM_ms(100);
	//切换通道到标准输入
	CS(0);
	ADS_BUFF[0] = ADC_GAIN_4|ADC_SPS_320;
	ADS1246_WriteReg(ADC_REG_SYS0,ADS_BUFF,1);
	ChangeMUX(MUX_NORMAL);			
	ADS_WR_Byte(ADC_CMD_RDATAC);						//连续读取	
	HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
	CS(1);//释放SPI
	
	return temp;
}


int32_t ADS1246_Read(void){
	uint8_t i;
	int32_t temp = 0;
	CS(0);
	//ADS_WR_Byte(ADC_CMD_RDATA);
	for(i=0;i<3;i++){
		temp = (temp<<8) | ADS_WR_Byte(ADC_CMD_NOP);
	}
	CS(1);	
	
	return temp;  
}


uint32_t ADS1246_OneRead(void){
	uint8_t i;
	uint32_t temp = 0;
	
	ADS1246_WaitBusy();
		CS(0);
	ADS_WR_Byte(ADC_CMD_RDATA);						//读取
	


	for(i=0;i<3;i++)
		temp = (temp<<8) | ADS_WR_Byte(ADC_CMD_NOP);

	CS(1);	
	
	return temp;  
}



void ADC_Task(void){
//	static uint16_t TimeBuf = 0;
	if(DRDY())return;
	
	ADC_Data.Point++;
	if(ADC_Data.Point >= ADC_BUFF_LEN)
	ADC_Data.Point = 0;
	
	ADC_Data.BuffSUM -=ADC_Data.Buff[ADC_Data.Point];
	
	ADC_Data.Buff[ADC_Data.Point] = ADS1246_Read();
	if(ADC_Data.Buff[ADC_Data.Point] > 8177880) ADC_Data.Buff[ADC_Data.Point] = 0;
	ADC_Data.BuffSUM +=ADC_Data.Buff[ADC_Data.Point];
	
	
	ADC_Data.Filter = ADC_Data.BuffSUM/ADC_BUFF_LEN;	
	ADC_Data.Valtage =(double)(ADC_Data.Filter)*2.048f/0xFFFFFF * 1000000;//放大10^6，去除小数
}


void ADC_Task2(void){

//	ADC_Data.Filter = ADS1246_OneRead();
//	ADC_Data.Valtage =(double)(ADC_Data.Filter)*2.048f/0xFFFFFF * 1000000;//放大10^6，去除小数
}

