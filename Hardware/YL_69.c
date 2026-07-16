#include "yl_69.h"

void YL69_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = YL69;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(YL69_PROT, &GPIO_InitStructure);
}

uint16_t YL69_ADC_Read(void)
{
	return ADC_GetValue(ADC_Channel_1, ADC_SampleTime_55Cycles5);
}

uint16_t YL69_Average_Data(void)
{
	uint32_t tempData = 0;
	for (uint8_t i = 0; i < YL69_READ_TIMES; i++)
	{
		tempData += YL69_ADC_Read();
		Delay_ms(5);
	}
	return (uint16_t)(tempData / YL69_READ_TIMES);
}

void YL69_PercentageData(uint8_t *Data)
{
	uint16_t adc = YL69_Average_Data();

	// 传感器特性：干燥→高ADC低%，湿润→低ADC高%
	// 线性映射: YL69_ADC_AIR→0%, YL69_ADC_WATER→100%
	if (adc >= YL69_ADC_AIR)
		*Data = 0;
	else if (adc <= YL69_ADC_WATER)
		*Data = 100;
	else
		*Data = (uint8_t)((uint32_t)(YL69_ADC_AIR - adc) * 100 / (YL69_ADC_AIR - YL69_ADC_WATER));
}
