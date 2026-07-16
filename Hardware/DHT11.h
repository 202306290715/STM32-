#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"                  // Device header
#include "delay.h"

#define DHT11       GPIO_Pin_8
#define DHT11_PROT  GPIOA

#define OUT 1
#define INT 0

#define DHT11_Low  GPIO_ResetBits(DHT11_PROT,DHT11)
#define DHT11_High  GPIO_SetBits(DHT11_PROT,DHT11)

void DHT11_Init(void);
u8 DHT11_Read_Data(u8 *humi, u8 *temp);  // 返回1=成功, 0=校验失败

#endif
