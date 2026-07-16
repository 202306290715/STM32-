#ifndef _YL_69_H_
#define _YL_69_H_

#include "stm32f10x.h"                  // Device header
#include "adcx.h"
#include "Delay.h"

#define YL69			GPIO_Pin_1
#define YL69_PROT		GPIOA

#define YL69_READ_TIMES	10

// YL-69 校准：根据实际传感器在空气中和水中的ADC读数调整
// 空气中干燥 → ADC约3300-4000（值越大越干），应映射到 0%
// 完全湿润   → ADC约100-300，应映射到 100%
#define YL69_ADC_AIR	3300   // 传感器在空气中的ADC值（调此值使空干时显示0%）
#define YL69_ADC_WATER	150    // 传感器完全浸水的ADC值（调此值使浸水时显示100%）

void YL69_Init(void);
uint16_t YL69_ADC_Read(void);
uint16_t YL69_Average_Data(void);
void YL69_PercentageData(uint8_t *Data);

#endif
