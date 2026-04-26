
#include "string.h"
#include "display.h"


//设置字符串占位符，在字符串末尾加上占位符，使字符串达到 MaxLen 长度
static void SetStringPlaceholder_Fater(char *buff,char Symbol,uint8_t MaxLen);
//设置字符串占位符，在字符串前面加上占位符，使字符串达到 MaxLen 长度
static void SetStringPlaceholder_Forward(char *buff,char Symbol,uint8_t MaxLen);
//设置字符串占位符，在字符串前/后加上占位符，使字符串达到 MaxLen 长度





/*******************************************************************************
*Name :            SetStringPlaceholder_Fater
*Syntax :          static void SetStringPlaceholder_Fater(char *buff,char Symbol,uint8_t MaxLen)
*Parameters(in) :
*                  buff :要设置占位符的字符串
*                  Symbol :占位的符号
*                  MaxLen :字符串的最大长度
*Parameters(out) : 无
*Return value :    无
*Description :     设置字符串占位符，在字符串末尾加上占位符，使字符串达到 MaxLen 长度
********************************************************************************/
static void SetStringPlaceholder_Fater(char *buff,char Symbol,uint8_t MaxLen)
{
    uint8_t i;
    uint8_t StrLenth = strlen(buff);//得到字符串长度

    if(MaxLen <= StrLenth)//最大长度 小于等于 字符串长度 则返回
    {
        return ;
    }

    for(i=StrLenth; i<MaxLen; i++) //循环加入占位符
    {
        buff[i]=Symbol;//加入空格
    }
    buff[MaxLen]=0x00;//加入结束

}


/*******************************************************************************
*Name :            SetStringPlaceholder_Forward
*Syntax :          static void SetStringPlaceholder_Forward(char *buff,char Symbol,uint8_t MaxLen)
*Parameters(in) :
*                  buff :要设置占位符的字符串，buff的存储空间需要大于MaxLen
*                  Symbol :要设置占位的符号
*                  MaxLen :加入占位符后字符串的最大长度
*Parameters(out) : 无
*Return value :    无
*Description :     设置字符串占位符，在字符串前面加上占位符，使字符串达到 MaxLen 长度
********************************************************************************/
static void SetStringPlaceholder_Forward(char *buff,char Symbol,uint8_t MaxLen)
{
    int i;
    uint32_t StrLenth = strlen(buff);//得到字符串长度

    if(MaxLen <= StrLenth)//最大长度 小于等于 字符串长度 则返回
    {
        return ;
    }
    for(i=MaxLen-1; i>=0; i--) //循环后移字符串
    {
        if(StrLenth > 0)
        {
            buff[i] = buff[StrLenth-1];//后移字符串
            --StrLenth;
        }
        else
        {
            buff[i] = Symbol;//加入占位符
        }
    }

    buff[MaxLen]=0x00;//加入结束
}





/*******************************************************************************
*Name :            SetStringPlaceholder
*Syntax :          static void SetStringPlaceholder(char *buff,char Symbol,uint8_t MaxLen,uint8_t mode)
*Parameters(in) :
*                  buff :要设置占位符的字符串，buff的存储空间需要大于MaxLen
*                  Symbol :要设置占位的符号
*                  MaxLen :加入占位符后字符串的最大长度
*                  mode   :0 在前面加入占位符，1 在后面加入占位符
*                  language :0 ascii,1 汉字
*Parameters(out) : 无
*Return value :    无
*Description :     设置字符串占位符，在字符串前/后加上占位符，使字符串达到 MaxLen 长度
*                  中文占位时因为使用的占位符使一个字节，而中文字符是两个字节，
*                  则需要在字库中使用两个占位符来表示一个中文字
********************************************************************************/
void SetStringPlaceholder(char *buff,char Symbol,uint8_t MaxLen,uint8_t mode,uint8_t language)
{
    if(mode==0)
    {
        MaxLen = language ? MaxLen * 2 :MaxLen;
        SetStringPlaceholder_Forward(buff,Symbol,MaxLen);
    }
    else if(mode==1)
    {
        MaxLen = language ? MaxLen * 2 :MaxLen;
        SetStringPlaceholder_Fater(buff,Symbol,MaxLen);
    }
}




/*========================================================================================================================主界面========开始*/






