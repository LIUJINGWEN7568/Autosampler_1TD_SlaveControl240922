#include "flag.h"

#include "stdarg.h"
syst system_flag;   					//system flag
char USART2_RX_BUFF[150] = {0};
char USART_RX_BUFF[150] = {0};
struct flag Userflag;


#define USART_TXBUFF_SIZE   256                                 //定义串口发送缓冲区大小 256字节
__align(8) char usart_txBuff[USART_TXBUFF_SIZE];                //字节对齐缓冲区



/*******************************************************************************
Name            :delay_us
Syntax          :void delay_us(uint32_t us)
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:printf 重定向
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/02/8
|******************************************************************************/
int fputc(int ch, FILE *f)
{
	static uint16_t delayUtil =0;

	HAL_UART_Transmit(&huart1, (unsigned char *)&ch, 1, 0xFFFF); 

	while(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_TC)!=SET)
	{
		if(++delayUtil>2000)
		{
			delayUtil = 0;
			break;
		}
	};

  return ch;
}


//usart2的printf()
void USART2_printf(char *fmt,...)
{
  uint32_t i,length;
  va_list ap;
  va_start(ap,fmt);
  vsprintf(usart_txBuff,fmt,ap);
  va_end(ap);
  length=strlen((const char*)usart_txBuff);
  while((USART2->ISR&0x40)==0);
  for(i=0;i<length;i++)
  {
    USART2->TDR=usart_txBuff[i];
    while((USART2->ISR&0x40)==0);
  }
}
 


/*******************************************************************************
Name            :System_LED_Drive
Syntax          :void System_LED_Drive(void)
Sync/Async      :-
Reentrancy      :Non Reentrant
Func						:系统led灯处理
Parameters(in)  :None              :
Parameters(out) :None              :-
Return value    :-                 :-
Description     :-                 :-
Call By         :ZY                :-
Date						:2021/06/11
|******************************************************************************/
void System_LED_Drive(void)
{
    static uint8_t led_count = 0;		
			if(++led_count > 10)
			{
					led_count = 0;
					HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);  		//LED 闪烁
					
					printf("{N1,test}");
			}
}