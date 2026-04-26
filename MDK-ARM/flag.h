#ifndef __FLAG_H__
#define __FLAG_H__


#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "gpio.h"
#include "usart.h"
#include "spi.h"
#include "AD1246.h"
//#include "logic.h"

#define ON 1
#define OFF 0



#define CS(n) 		if(n) HAL_GPIO_WritePin(CS_GPIO_Port,CS_Pin, GPIO_PIN_SET);\
										HAL_GPIO_WritePin(CS_GPIO_Port,CS_Pin, GPIO_PIN_RESET);

#define START(n) 	if(n) HAL_GPIO_WritePin(START_GPIO_Port,START_Pin, GPIO_PIN_SET);\
										HAL_GPIO_WritePin(START_GPIO_Port,START_Pin, GPIO_PIN_RESET);

#define RESET(n) 	if(n) HAL_GPIO_WritePin(RESET_GPIO_Port,RESET_Pin, GPIO_PIN_SET);\
										    HAL_GPIO_WritePin(RESET_GPIO_Port,RESET_Pin, GPIO_PIN_RESET);									
																				
#define DRDY()   		HAL_GPIO_ReadPin(DRDY_GPIO_Port,DRDY_Pin)



//供电使能
#define EN(n) 		if(n) HAL_GPIO_WritePin(EN_GPIO_Port,EN_Pin, GPIO_PIN_SET);\
										HAL_GPIO_WritePin(EN_GPIO_Port,EN_Pin, GPIO_PIN_RESET);






/************************ SYSTEM TIME TYPE STRUCT *****************************/
typedef union
{
    unsigned int interface;
    struct
    {
        unsigned char system_1ms      : 1;
        unsigned char system_10ms     : 1;
        unsigned char system_200ms    : 1;
        unsigned char system_500ms    : 1;
    } bits;
} syst;



struct flag
{
	 uint8_t uart_get_value 					: 1;  //串口接收到数据标志位
		
};


extern syst system_flag;   					//system flag
extern struct flag Userflag;
extern void System_LED_Drive(void);

extern char USART2_RX_BUFF[150];
extern char USART_RX_BUFF[150] ;

extern void USART2_printf(char *fmt,...);



#endif