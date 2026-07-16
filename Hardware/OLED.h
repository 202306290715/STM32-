#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"
/*引脚配置*/

#define OLED_SCL			GPIO_Pin_1
#define OLED_SDA			GPIO_Pin_0
#define OLED_PROT  			GPIOB

#define OLED_W_SCL(x)		GPIO_WriteBit(OLED_PROT, OLED_SCL, (BitAction)(x))
#define OLED_W_SDA(x)		GPIO_WriteBit(OLED_PROT, OLED_SDA, (BitAction)(x))


void OLED_Init(void);   //初始化OLED屏幕
void OLED_Clear(void);   //清除OLED屏幕
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);   //在几行几列显示字符
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);  //在几行几列显示字符串
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);   //在几行几列显示无符号数字数据，有几位长度
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);//在几行几列显示有符号数字数据，有几位长度
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowChinese(uint8_t Line, uint8_t Column, uint8_t num);          //在几行几列显示中文
#endif
