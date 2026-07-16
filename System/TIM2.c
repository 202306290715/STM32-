#include "tim2.h"

static uint8_t buzzer_beep_cnt = 0;
volatile uint16_t g_sys_tick_ms = 0;   // 系统毫秒计数，ISR内每2ms加2

void Timer2_Init(u16 Prescaler, u16 Period)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = Period;
	TIM_TimeBaseInitStructure.TIM_Prescaler = Prescaler;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);

	TIM_Cmd(TIM2, ENABLE);
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
	{
		g_sys_tick_ms += 2;     // 系统毫秒计数，timer每2ms中断一次
		Key_scan();

		if (DS18B20_750ms_Flag)
		{
			ds18b20_time += 2;
		}

		// 自动模式：根据土壤湿度阈值控制供水泵和排水泵
		if (mode)
		{
			// 供水泵 (Relay2)：土壤湿度过低时开启
			if (sensorData.soilHumi < Sensorthreshold.supplyThreshold)
				Relay_ON(0);
			else
				Relay_OFF(0);

			// 排水泵 (Relay1)：土壤湿度过高时开启
			if (sensorData.soilHumi > Sensorthreshold.drainThreshold)
				Relay_ON(1);
			else
				Relay_OFF(1);

			// 蜂鸣器：任一泵运行时响起
			if ((sensorData.soilHumi < Sensorthreshold.supplyThreshold) ||
				(sensorData.soilHumi > Sensorthreshold.drainThreshold))
				Buzzer_ON();
			else
				Buzzer_OFF();
		}

		// 长按KEY4切换手动/自动模式
		if (KeyNum == 44)
		{
			KeyNum = 0;
			mode = !mode;
			Buzzer_ON();
			buzzer_beep_cnt = 1;
		}

		// 蜂鸣器延时关闭（ISR每2ms进入一次，计数50次=100ms）
		if (buzzer_beep_cnt > 0)
		{
			buzzer_beep_cnt++;
			if (buzzer_beep_cnt > 50)
			{
				Buzzer_OFF();
				buzzer_beep_cnt = 0;
			}
		}

		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}
