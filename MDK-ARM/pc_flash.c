/*
STM32-G0-G4-F1
pc_flash.c
*/


#include "pc_flash.h"
/*******************************************************************************
*Name :            pcM_FlashWrite_Bit64
*Syntax :          uint32_t pcM_FlashWrite_Bit64(uint32_t address,uint64_t *data,uint32_t datasize)
*Parameters(in) :
*                  address  :要写入到的Flash地址
*                  datasize :要写入数据的个数
*Parameters(out) :
*                  indata   :要写入的数据
*Return value :    0写入成功、0x10擦除错误
*Description :     写入64位的数据到Flash
********************************************************************************/
uint32_t pcM_FlashWrite_Bit64(uint32_t address,uint64_t *indata,uint32_t datasize)
{
    FLASH_EraseInitTypeDef Erase1;//定义擦除结构
    uint32_t PageError=0;
    uint32_t ret=0;
    int i;
	
#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

    Erase1.PageAddress = address;
#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

    Erase1.Page = ((address - FLASH_BASE) / FLASH_PAGE_SIZE);													//要擦除的起始页

#endif
    /*endif----#if(STM32_FLASH_SELECT == STM32_FLASH_F1)*/


    Erase1.Banks = FLASH_BANK_1;																											//BANK区域选择

    Erase1.TypeErase = FLASH_TYPEERASE_PAGES;																					//擦除类型，页擦除
    Erase1.NbPages = (datasize * sizeof(indata[0])) / FLASH_PAGE_SIZE;								//计算得到要擦除的页数
    if((datasize * sizeof(indata[0])) % FLASH_PAGE_SIZE)Erase1.NbPages += 1;					//计算如果有余数，说明不是整页，需要加1页
		
    HAL_FLASH_Unlock();																																//Flash解锁
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成
    HAL_FLASHEx_Erase(&Erase1, &PageError);																						//擦除Flash
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成


    /*写入数据*/
    if(PageError == 0xFFFFFFFF)																												//擦除成功
    {
        for(i=0; i<datasize; i++)
        {
            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, address + i*8, indata[i]);	//写入数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																//等待Flash操作完成
        }
    }
    else
    {
        ret = 0x10;																																			//擦除错误
    }
    /*写入数据*/
    HAL_FLASH_Lock();																																	  //Flash上锁

    return ret;
}


/*******************************************************************************
*Name :            pcM_FlashRead_Bit64
*Syntax :          void pcM_FlashRead_Bit64(uint32_t address,uint64_t *data,uint32_t datasize)
*Parameters(in) :
*                  address  :要读取数据的Flash地址
*                  datasize :要读取数据的个数
*Parameters(out) :
*                  outdata  :读取数据存放的空间
*Return value :    无
*Description :     从Flash中读取64位的数据
********************************************************************************/
void pcM_FlashRead_Bit64(uint32_t address,uint64_t *outdata,uint32_t datasize)
{
    uint32_t tempSize = sizeof(outdata[0]);
    int i;

    for(i=0; i<datasize; i++)
    {
        outdata[i] = *(uint64_t *)(address + (i * tempSize));
    }
}



/*******************************************************************************
*Name :            pcM_FlashWrite_Bit32
*Syntax :          uint32_t pcM_FlashWrite_Bit32(uint32_t address,uint32_t *indata,uint32_t datasize)
*Parameters(in) :
*                  address  :要写入到的Flash地址
*                  datasize :要写入数据的个数
*Parameters(out) :
*                  indata   :要写入的数据
*Return value :    0写入成功、0x10擦除错误
*Description :     写入32位的数据到Flash
********************************************************************************/
uint32_t pcM_FlashWrite_Bit32(uint32_t address,uint32_t *indata,uint32_t datasize)
{
    FLASH_EraseInitTypeDef Erase1;//定义擦除结构
    uint64_t wdata=0;
    uint32_t PageError=0;
    uint32_t ret=0;
    int i=0;

    if(datasize < 1)return 0x09;																											//长度错误


#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

    Erase1.PageAddress = address;
#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

    Erase1.Page = ((address - FLASH_BASE) / FLASH_PAGE_SIZE);													//要擦除的起始页

#endif
    /*endif----#if(STM32_FLASH_SELECT == STM32_FLASH_F1)*/

    Erase1.Banks = FLASH_BANK_1;																											//BANK区域选择

    Erase1.TypeErase = FLASH_TYPEERASE_PAGES;																					//擦除类型，页擦除

    Erase1.NbPages = (datasize * sizeof(indata[0])) / FLASH_PAGE_SIZE;								//计算得到要擦除的页数
    if((datasize * sizeof(indata[0])) % FLASH_PAGE_SIZE)Erase1.NbPages += 1;					//计算如果有余数，说明不是整页，需要加1页


    HAL_FLASH_Unlock();																																//Flash解锁
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成
    HAL_FLASHEx_Erase(&Erase1, &PageError);																						//擦除Flash
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成

    if(PageError == 0xFFFFFFFF)																												//擦除成功
    {


#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

        for(i=0; i<datasize; i++)
        {
            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address + i*4, indata[i]);	//写入32位数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

        for(i=0; i<datasize; i+=2)																												//循环一次累加2,因为一次写两个32位数据
        {
            wdata=0;

            wdata = indata[i];																														//组合数据，第一个数据放入低位，低位先写入

            if((i+1) == datasize)																													//数据个数是单数时，达到最大个数
            {
                wdata |= 0xFFFFFFFFULL << 32;																								//组合数据，第二个数据放入高位，高位后写入
            }
            else
            {
                wdata |= (uint64_t)indata[i+1] << 32;
            }

            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, address + i*4, wdata);	//写入64位数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#endif
        /*endif----#if(STM32_FLASH_SELECT == STM32_FLASH_F1)*/

    }
    else
    {
        ret = 0x10;																																			//擦除错误
    }

    HAL_FLASH_Lock();																																	//Flash上锁

    return ret;
}




/*******************************************************************************
*Name :            pcM_FlashRead_Bit32
*Syntax :          void pcM_FlashRead_Bit32(uint32_t address,uint32_t *outdata,uint32_t datasize)
*Parameters(in) :
*                  address  :要读取数据的Flash地址
*                  datasize :要读取数据的个数
*Parameters(out) :
*                  outdata  :读取数据存放的空间
*Return value :    无
*Description :     从Flash中读取32位的数据
********************************************************************************/
void pcM_FlashRead_Bit32(uint32_t address,uint32_t *outdata,uint32_t datasize)
{
    uint32_t tempSize = sizeof(outdata[0]);
    int i;

    for(i=0; i<datasize; i++)
    {
        outdata[i] = *(uint32_t *)(address + (i * tempSize));
    }
}






/*******************************************************************************
*Name :            pcM_FlashWrite_Bit16
*Syntax :          uint32_t pcM_FlashWrite_Bit16(uint32_t address,uint32_t *indata,uint32_t datasize)
*Parameters(in) :
*                  address  :要写入到的Flash地址
*                  datasize :要写入数据的个数
*Parameters(out) :
*                  indata   :要写入的数据
*Return value :    0写入成功、0x10擦除错误
*Description :     写入16位的数据到Flash
********************************************************************************/
uint32_t pcM_FlashWrite_Bit16(uint32_t address,uint16_t *indata,uint32_t datasize)
{
    FLASH_EraseInitTypeDef Erase1;//定义擦除结构
    uint64_t wdata=0;
    uint32_t PageError=0;
    uint32_t ret=0;
    int i=0;

    if(datasize < 1)return 0x09;																											//长度错误


#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

    Erase1.PageAddress = address;
#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

    Erase1.Page = ((address - FLASH_BASE) / FLASH_PAGE_SIZE);													//要擦除的起始页

#endif
    /*endif----#if(STM32_FLASH_SELECT == STM32_FLASH_F1)*/

    Erase1.Banks = FLASH_BANK_1;																											//BANK区域选择

    Erase1.TypeErase = FLASH_TYPEERASE_PAGES;																					//擦除类型，页擦除

    Erase1.NbPages = (datasize * sizeof(indata[0])) / FLASH_PAGE_SIZE;								//计算得到要擦除的页数
    if((datasize * sizeof(indata[0])) % FLASH_PAGE_SIZE)Erase1.NbPages += 1;					//计算如果有余数，说明不是整页，需要加1页


    HAL_FLASH_Unlock();																																//Flash解锁
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成
    HAL_FLASHEx_Erase(&Erase1, &PageError);																						//擦除Flash
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成

    if(PageError == 0xFFFFFFFF)																												//擦除成功
    {


#if(STM32_FLASH_SELECT == STM32_FLASH_F1)

        for(i=0; i<datasize; i++)
        {
            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, address + i*2, indata[i]);	//写入16位数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

        int j;

        for(i=0; i<datasize; i+=4)																												//循环一次累加4,因为一次写 4个 16位数据
        {
            wdata=0;

            if(datasize - i < 4)																												  //剩余写入数据小于4个，总长度 - 已写入长度 < 4 个
            {
                for(j=0; j<datasize%4; j++)																										//组合数据
                {
                    wdata |= (uint64_t)indata[i+j] << (16 * j);
                }

                for(j=j; j<4; j++)																												//组合数据，数据不足64位，用0xFFFF补位
                {
                    wdata |= 0xFFFFULL << (16 * j);
                }
            }
            else
            {
                for(j=0; j<4; j++)																														//组合数据，组合4个16位数据 放入 wdata
                {
                    wdata |= (uint64_t)indata[i+j] << (16 * j);
                }
            }

            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, address + i*2, wdata);	//写入64位数据,
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#endif
        /*endif----#if(STM32_FLASH_SELECT == STM32_FLASH_F1)*/



    }
    else
    {
        ret = 0x10;																																			//擦除错误
    }

    HAL_FLASH_Lock();																																	//Flash上锁

    return ret;

}





//从Flash中读取16位的数据
void     pcM_FlashRead_Bit16(uint32_t address,uint16_t *outdata,uint32_t datasize)
{
    uint32_t tempSize = sizeof(outdata[0]);
    int i;

    for(i=0; i<datasize; i++)
    {
        outdata[i] = *(uint16_t *)(address + (i * tempSize));
    }
}








/*******************************************************************************
*Name :            pcM_FlashWrite_Bit8
*Syntax :          uint32_t pcM_FlashWrite_Bit8(uint32_t address,uint8_t *indata,uint32_t datasize)
*Parameters(in) :
*                  address  :要写入到的Flash地址
*                  datasize :要写入数据的个数
*Parameters(out) :
*                  indata   :要写入的数据
*Return value :    0写入成功、0x10擦除错误、0x09长度错误、0x01错误、0x02忙、0x03超时
*Description :     写入8位的数据到Flash
********************************************************************************/
uint32_t pcM_FlashWrite_Bit8(uint32_t address,uint8_t *indata,uint32_t datasize)
{
    FLASH_EraseInitTypeDef Erase1;//定义擦除结构

    uint32_t PageError=0;//接收擦除错误码
    uint32_t ret=0;//接收返回码
    int i=0,j=0;

    if(datasize < 1)return 0x09;																											//长度错误


#if (STM32_FLASH_SELECT == STM32_FLASH_F1)

    Erase1.PageAddress = address;
#elif (STM32_FLASH_SELECT == STM32_FLASH_G0_G4)

    Erase1.Page = ((address - FLASH_BASE) / FLASH_PAGE_SIZE);													//要擦除的起始页

#endif
    Erase1.Banks = FLASH_BANK_1;																											//BANK区域选择

    Erase1.TypeErase = FLASH_TYPEERASE_PAGES;																					//擦除类型，页擦除

    Erase1.NbPages = (datasize * sizeof(indata[0])) / FLASH_PAGE_SIZE;								//计算得到要擦除的页数
    if((datasize * sizeof(indata[0])) % FLASH_PAGE_SIZE)Erase1.NbPages += 1;					//计算如果有余数，说明不是整页，需要加1页


    HAL_FLASH_Unlock();																																//Flash解锁
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成
    HAL_FLASHEx_Erase(&Erase1, &PageError);																						//擦除Flash
    FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);																	//等待Flash操作完成



    if(PageError == 0xFFFFFFFF)																												//擦除成功
    {


#if(STM32_FLASH_SELECT == STM32_FLASH_F1)
        uint16_t wdata=0;//存放要写入的数据
        for(i=0; i<datasize; i+=2)																												//循环一次累加2,因为一次写两个8位数据
        {
            wdata=0;

            wdata = indata[i];																														//组合数据，第一个数据放入低位，低位先写入

            if((i+1) == datasize)																													//数据个数是单数时，达到最大个数
            {
                wdata |= 0xFFULL << 8;																										//组合数据，第二个数据放入高位，高位后写入
            }
            else
            {
                wdata |= (uint16_t)indata[i+1] << 8;
            }

            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, address + i*1, wdata);		//写入16位数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#elif(STM32_FLASH_SELECT == STM32_FLASH_G0_G4)
        uint64_t wdata=0;//存放要写入的数据
        for(i=0; i<datasize; i+=8)																												//循环一次累加8,因为一次写八个8位数据
        {
            wdata=0;

            if(datasize - i < 8)																												  //剩余写入数据小于8个字节，总长度 - 已写入长度 < 8 个字节时
            {
                for(j=0; j<datasize%8; j++)																										//组合数据
                {
                    wdata |= (uint64_t)indata[i+j] << (8 * j);
                }

                for(j=j; j<8; j++)																										//组合数据，数据不足64位，用0xFF补位
                {
                    wdata |= 0xFFULL << (8 * j);
                }
            }
            else
            {
                for(j=0; j<8; j++)																														//组合数据，组合8个 8位数据 放入 wdata
                {
                    wdata |= (uint64_t)indata[i+j] << (8 * j);
                }
            }

            ret = HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, address + i*1, wdata);	//写入64位数据
            FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);															//等待Flash操作完成
        }

#endif

    }
    else
    {
        ret = 0x10;																																			//擦除错误
    }

    HAL_FLASH_Lock();																																	//Flash上锁

    return ret;
}


/*******************************************************************************
*Name :            pcM_FlashRead_Bit8
*Syntax :          void pcM_FlashRead_Bit8(uint32_t address,uint8_t *outdata,uint32_t datasize)
*Parameters(in) :
*                  address  :要读取数据的Flash地址
*                  datasize :要读取数据的个数
*Parameters(out) :
*                  outdata  :读取数据存放的空间
*Return value :    无
*Description :     从Flash中读取8位的数据
********************************************************************************/
void pcM_FlashRead_Bit8(uint32_t address,uint8_t *outdata,uint32_t datasize)
{
    uint32_t tempSize = sizeof(outdata[0]);
    int i;

    for(i=0; i<datasize; i++)
    {
        outdata[i] = *(uint8_t *)(address + (i * tempSize));
    }
}




