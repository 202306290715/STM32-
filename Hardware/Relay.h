#ifndef	__RELAY_H
#define	__RELAY_H

#include "stm32f10x.h"                  // Device header

#define Relay1		GPIO_Pin_12
#define Relay2		GPIO_Pin_13
#define Relay_PROT	GPIOB

void Relay_Init(void);//对继电器1和继电器2进行初始化
void Relay_ON(u8 num);//开启继电器1则num为1开启排水，开启继电器2则num为0开启灌溉。
void Relay_OFF(u8 num);//关闭继电器1则num为1停止排水，关闭继电器2则num为0停止灌溉。

#endif
