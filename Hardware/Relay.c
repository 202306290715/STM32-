#include "relay.h"    //引入继电器的头文件


void Relay_Init(void)
{
	//开启GPIOB时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	//配置GPIO_PIN_12、GPIO_PIN_13;继电器排水，供水
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = Relay1 | Relay2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(Relay_PROT, &GPIO_InitStructure);
	
	GPIO_ResetBits(Relay_PROT, Relay1);//为GPIO_PIN_12置低电平，即继电器1的排水模式关
	GPIO_ResetBits(Relay_PROT, Relay2);//为GPIO_PIN_12置低电平，即继电器2的供水模式关
}

void Relay_ON(u8 num)
{
	if(num)   //如果开启继电器1进行排水那就为GPIO_PIN_12置高电平；
	{
		GPIO_SetBits(Relay_PROT, Relay1);
	}
	else     //如果开启继电器2进行供水那就为GPIO_PIN_13置高电平；
	{
		GPIO_SetBits(Relay_PROT, Relay2);
	}
}

void Relay_OFF(u8 num)
{
	if(num)    //如果关闭继电器1进行排水那就为GPIO_PIN_12置低电平；
	{
		GPIO_ResetBits(Relay_PROT, Relay1);
	}
	else      //如果关闭继电器2进行供水那就为GPIO_PIN_13置低电平；
	{
		GPIO_ResetBits(Relay_PROT, Relay2);
	}
}
