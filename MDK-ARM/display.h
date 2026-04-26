

#ifndef __DISPLAY_H__
#define __DISPLAY_H__
#include "main.h"


//方案1
#define DEFAULT_BACK_COLOR 					BLACK 									//默认 背景色
#define DEFAULT_VALUE_COLOR 				GREEN 									//默认 背景色

//方案2
//#define DEFAULT_BACK_COLOR 					 	SWHITE								//默认 背景色
//#define DEFAULT_VALUE_COLOR 				WHITE 									//默认 值 颜色

//#define DEFAULT_BACK_COLOR 					 	WHITE								//默认 背景色
////方案3
//#define DEFAULT_BACK_COLOR 					 	BLACK								//默认 背景色
//#define DEFAULT_VALUE_COLOR 				WHITE 									//默认 值 颜色
//#define DEFAULT_BACK_COLOR 					 	WHITE								//默认 背景色
//#define DEFAULT_VALUE_COLOR 				WHITE 									//默认 值 颜色




#define OTHER_LABEL_FONT_COLOR 			WHITE 		//其他标签 字   颜色
#define OTHER_LABEL_BACK_COLOR 			DEFAULT_BACK_COLOR 			//其他标签 背景 颜色


#define OTHER_VALUE_COLOR     			DEFAULT_VALUE_COLOR 		//其他 参数值 颜色
#define OTHER_VALUE_BACK_COLOR     	DEFAULT_BACK_COLOR 			//其他 参数值 的 背景 颜色


//方案1
//#define WEIGHT_BACK_COLOR 					SWHITE 									//重量的 背景 色
//#define WEIGHT_FONT_COLOR						WHITE 									//重量的 值 颜色

//方案2
//#define WEIGHT_BACK_COLOR 					LARKBLUE 									//重量的 背景 色
//#define WEIGHT_FONT_COLOR						WHITE 									//重量的 值 颜色

//方案3
#define WEIGHT_BACK_COLOR 					0xE0A1 									//重量的 背景 色
#define WEIGHT_FONT_COLOR						WHITE 									//重量的 值 颜色






//设置字符串占位符，在字符串前/后加上占位符，使字符串达到 MaxLen 长度
void SetStringPlaceholder(char *buff,char Symbol,uint8_t MaxLen,uint8_t mode,uint8_t language);

#endif




