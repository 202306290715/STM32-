#include "ldr.h"

void LDR_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = LDR;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LDR_PROT, &GPIO_InitStructure);
}

uint16_t LDR_ADC_Read(void)
{
	return ADC_GetValue(ADC_Channel_5, ADC_SampleTime_55Cycles5);
}

uint16_t LDR_Average_Data(void)
{
	uint32_t tempData = 0;
	for (uint8_t i = 0; i < LDR_READ_TIMES; i++)
	{
		tempData += LDR_ADC_Read();
		Delay_ms(5);
	}
	return (uint16_t)(tempData / LDR_READ_TIMES);
}

// 光照强度查表: 将ADC值(0-410)直接映射为Lux(0-999)
// 表长256项，间隔16个ADC单位，线性插值
void LDR_LuxData(uint16_t *Lux)
{
	uint16_t adc = LDR_Average_Data();
	uint32_t result;

	// 传感器特性：光照越强→ADC越低（光敏电阻分压）
	// ADC≈3300(暗) → 0 Lux,  ADC≈100(强光) → 9999 Lux
	// 用简单的反向线性映射
	if (adc >= 3300)
		result = 0;
	else if (adc <= 100)
		result = 9999;
	else
		result = (uint32_t)(3300 - adc) * 9999 / (3300 - 100);

	if (result > 9999) result = 9999;
	*Lux = (uint16_t)result;
}
