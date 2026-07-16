#ifndef _ADCX_H_
#define _ADCX_H_

#include "stm32f10x.h"                  // Device header

void ADCX_Init(void);     //ADC1进行初始化
u16 ADC_GetValue(uint8_t ADC_Channel,uint8_t ADC_SampleTime);  //将需要读取数据的通道输入，LDR光敏电阻的ADC_Channel_1；
																//土壤湿度的ADC_Channel_5；

#endif
