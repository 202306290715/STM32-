#include "dht11.h"

void DHT11_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
}

static void DHT11_Mode(u8 mode)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	if (mode)
	{
		GPIO_InitStructure.GPIO_Pin = DHT11;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	}
	else
	{
		GPIO_InitStructure.GPIO_Pin = DHT11;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	}
	GPIO_Init(DHT11_PROT, &GPIO_InitStructure);
}

static void DHT11_Sends_Start(void)
{
	DHT11_Mode(OUT);
	DHT11_Low;
	Delay_ms(18);
	DHT11_High;
	Delay_us(40);
}

static u8 DHT11_Sends_Response(void)
{
	u16 tick = 0;

	DHT11_Mode(INT);

	while (GPIO_ReadInputDataBit(DHT11_PROT, DHT11) == 0 && tick < 200)
	{
		tick++;
		Delay_us(1);
	}
	if (tick >= 200) return 0;
	tick = 0;

	while (GPIO_ReadInputDataBit(DHT11_PROT, DHT11) == 1 && tick < 200)
	{
		tick++;
		Delay_us(1);
	}
	if (tick >= 200) return 0;

	return 1;
}

static u8 DHT11_Read_Byte(void)
{
	u8 data = 0;
	u16 tick;

	for (u8 i = 0; i < 8; i++)
	{
		DHT11_Mode(INT);

		tick = 0;
		while (GPIO_ReadInputDataBit(DHT11_PROT, DHT11) == 0 && tick < 200)
		{
			tick++;
			Delay_us(1);
		}

		data <<= 1;
		Delay_us(40);

		if (GPIO_ReadInputDataBit(DHT11_PROT, DHT11) == 1)
			data |= 0x01;

		tick = 0;
		while (GPIO_ReadInputDataBit(DHT11_PROT, DHT11) == 1 && tick < 200)
		{
			tick++;
			Delay_us(1);
		}
	}
	return data;
}

u8 DHT11_Read_Data(u8 *humi, u8 *temp)
{
	u8 DATA[5];

	DHT11_Sends_Start();
	if (!DHT11_Sends_Response())
		return 0;

	for (u8 i = 0; i < 5; i++)
		DATA[i] = DHT11_Read_Byte();

	Delay_ms(1);

	if ((u8)(DATA[0] + DATA[1] + DATA[2] + DATA[3]) != DATA[4])
	{
		*humi = 0;
		*temp = 0;
		return 0;
	}

	*humi = DATA[0];
	*temp = DATA[2];
	return 1;
}
