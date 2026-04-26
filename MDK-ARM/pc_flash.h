/*

pc_flash.h

*/
#include "main.h"







#define STM32_G0_G4_FLASH_SELECT 0		//G0_G4开关


/*单片机型号*/
#define STM32_FLASH_G0_G4 					1													//G0_G4开关
#define STM32_FLASH_F1 							2													//F1开关



/* 单片机型号选择 */
#define STM32_FLASH_SELECT 					STM32_FLASH_G0_G4					//FLASH 单片机型号选择



#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

#endif




//写入64位的数据到Flash
uint32_t pcM_FlashWrite_Bit64(uint32_t address,uint64_t *indata,uint32_t datasize);

//从Flash中读取64位的数据
void     pcM_FlashRead_Bit64(uint32_t address,uint64_t *outdata,uint32_t datasize);



//写入32位的数据到Flash
uint32_t pcM_FlashWrite_Bit32(uint32_t address,uint32_t *indata,uint32_t datasize);

//从Flash中读取32位的数据
void     pcM_FlashRead_Bit32(uint32_t address,uint32_t *outdata,uint32_t datasize);



//写入16位的数据到Flash
uint32_t pcM_FlashWrite_Bit16(uint32_t address,uint16_t *indata,uint32_t datasize);

//从Flash中读取16位的数据
void     pcM_FlashRead_Bit16(uint32_t address,uint16_t *outdata,uint32_t datasize);




//写入8位的数据到Flash
uint32_t pcM_FlashWrite_Bit8(uint32_t address,uint8_t *indata,uint32_t datasize);

//从Flash中读取8位的数据
void     pcM_FlashRead_Bit8(uint32_t address,uint8_t *outdata,uint32_t datasize);







