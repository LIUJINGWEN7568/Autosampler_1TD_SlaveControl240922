/* *****************************************************************
*Copyright (C), 2019-2023, TTT
*Filename:          M_File_Tools.h
*Author  :          ZY
*Created Date :     15/02/2023
*Abstract   :       工具函数
*History :
*V1.0.0   : Initial (by ZY，15/02/2023)
***************************************************************** */
#ifndef __M_FILE_TOOLS_H__
#define __M_FILE_TOOLS_H__


#include "M_File_Flag.h"


/** 数据去头尾
* @value  传入要去头尾的数据,并且返回为value
*/
void ToolsM_Trim(char * value);

/** 数据做分割
* @src  			数据源
* @separator 	分割依据
* @dest				输出到目标值
* @num  			分割数量 
*/
void ToolsM_split(char *src,const char *separator,char **dest,int *num);

/** 数据比较
* @source			数据源
* @dest       比较源
* @return			输出 1： 源相等   0： 源不等 
*/
int ToolsM_strcmp1(char *source, char *dest);
	
/** 目标源是否包含数据
* @src				目标源
* @dest				被包含数据
* @return     输出 1： 包含   0： 不包含
*/
uint8_t ToolsM_strContain(char*src,char*dest);

#endif



