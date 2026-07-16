#include "stm32f10x.h"
#include "adcx.h"
#include "ldr.h"
#include "oled.h"
#include "dht11.h"
#include "led.h"
#include "key.h"
#include "tim2.h"
#include "usart.h"
#include "yl_69.h"
#include "sensormodules.h"
#include "flash.h"

#define KEY_1	1
#define KEY_2	2
#define KEY_3	3
#define KEY_4	4

#define FLASH_START_ADDR	0x0800FC00

SensorModules sensorData;
SensorThresholdValue Sensorthreshold;

uint8_t menu = 1;
uint8_t mode = 0;
uint8_t settingsSel = 1;

/*
   OLED 0.96" 128x64 布局规则：
   - 4行文字，每行高16像素
   - 中文: 16px宽, 每行最多8个 (OLED_ShowChinese Column=1~8)
   - ASCII: 8px宽, 每行最多16个 (OLED_ShowChar Column=1~16)
   - 4中文(col1-4) = 像素0-63, 之后ASCII从col9开始(start=64)
   - 5中文(col1-5) = 像素0-79, 之后ASCII从col11开始(start=80)

   中文字库索引(Hzk1):
   0=智 1=慧 2=农 3=业 4=大 5=系 6=统 7=温 8=度 9=湿 10=土 11=壤
   12=环 13=境 14=光 15=照 16=系 17=统 18=模 19=式 20=手 21=动 22=自
   23=强 24=度 25=山 26=东 27=学 28=田 29=间 30=空 31=气 32=供 33=水
   34=泵 35=排 36=状 37=态 38=选 39=择 40=阈 41=值 42=能 43=灌 44=溉
*/

// ===================== 第1页: 山东农业大学 + 田间智能灌溉系统 =====================
void OLED_Page1(void)
{
	// "山东农业大学" 6字, 居中 col2-7
	OLED_ShowChinese(1, 2, 25); // 山
	OLED_ShowChinese(1, 3, 26); // 东
	OLED_ShowChinese(1, 4, 2);  // 农
	OLED_ShowChinese(1, 5, 3);  // 业
	OLED_ShowChinese(1, 6, 4);  // 大
	OLED_ShowChinese(1, 7, 27); // 学

	OLED_ShowChinese(3, 1, 28); // 田
	OLED_ShowChinese(3, 2, 29); // 间
	OLED_ShowChinese(3, 3, 0);  // 智
	OLED_ShowChinese(3, 4, 42); // 能
	OLED_ShowChinese(3, 5, 43); // 灌
	OLED_ShowChinese(3, 6, 44); // 溉
	OLED_ShowChinese(3, 7, 5);  // 系
	OLED_ShowChinese(3, 8, 6);  // 统
}

// ===================== 第2页: 空气温度 + 空气湿度 + 光照强度 =====================
void OLED_Page2(void)
{
	// Line1: 空气温度:XX C  4中文→像素0-63, ASCII从col9开始
	OLED_ShowChinese(1, 1, 30); // 空
	OLED_ShowChinese(1, 2, 31); // 气
	OLED_ShowChinese(1, 3, 7);  // 温
	OLED_ShowChinese(1, 4, 8);  // 度
	OLED_ShowChar(1, 9,  ':');  // 冒号 (ASCII col9=像素64)
	OLED_ShowNum(1,  10, sensorData.temp, 2); // 温度值
	OLED_ShowChar(1, 12, 'C');

	// Line2: 空气湿度:XX %
	OLED_ShowChinese(2, 1, 30); // 空
	OLED_ShowChinese(2, 2, 31); // 气
	OLED_ShowChinese(2, 3, 9);  // 湿
	OLED_ShowChinese(2, 4, 8);  // 度
	OLED_ShowChar(2, 9,  ':');
	OLED_ShowNum(2,  10, sensorData.humi, 2);
	OLED_ShowChar(2, 12, '%');

	// Line3: 光照强度:XXXX
	OLED_ShowChinese(3, 1, 14); // 光
	OLED_ShowChinese(3, 2, 15); // 照
	OLED_ShowChinese(3, 3, 23); // 强
	OLED_ShowChinese(3, 4, 24); // 度
	OLED_ShowChar(3, 9,  ':');
	OLED_ShowNum(3,  10, sensorData.lux / 10, 3);
}

// ===================== 第3页: 土壤温度+湿度+供水泵+排水泵 =====================
void OLED_Page3(void)
{
	// Line1: 土壤温度:XX C  4中文, ASCII col9
	OLED_ShowChinese(1, 1, 10); // 土
	OLED_ShowChinese(1, 2, 11); // 壤
	OLED_ShowChinese(1, 3, 7);  // 温
	OLED_ShowChinese(1, 4, 8);  // 度
	OLED_ShowChar(1, 9,  ':');
	OLED_ShowNum(1,  10, (uint8_t)sensorData.soilTemp, 2);
	OLED_ShowChar(1, 12, 'C');

	// Line2: 土壤湿度:XX %
	OLED_ShowChinese(2, 1, 10); // 土
	OLED_ShowChinese(2, 2, 11); // 壤
	OLED_ShowChinese(2, 3, 9);  // 湿
	OLED_ShowChinese(2, 4, 8);  // 度
	OLED_ShowChar(2, 9,  ':');
	OLED_ShowNum(2,  10, sensorData.soilHumi, 2);
	OLED_ShowChar(2, 12, '%');

	// Line3: 供水泵状态:ON   5中文→像素0-79, ASCII从col11开始
	OLED_ShowChinese(3, 1, 32); // 供
	OLED_ShowChinese(3, 2, 33); // 水
	OLED_ShowChinese(3, 3, 34); // 泵
	OLED_ShowChinese(3, 4, 36); // 状
	OLED_ShowChinese(3, 5, 37); // 态
	OLED_ShowChar(3, 11, ':');
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_13))
		OLED_ShowString(3, 12, "ON ");
	else
		OLED_ShowString(3, 12, "OFF");

	// Line4: 排水泵状态:ON   5中文, ASCII col11
	OLED_ShowChinese(4, 1, 35); // 排
	OLED_ShowChinese(4, 2, 33); // 水
	OLED_ShowChinese(4, 3, 34); // 泵
	OLED_ShowChinese(4, 4, 36); // 状
	OLED_ShowChinese(4, 5, 37); // 态
	OLED_ShowChar(4, 11, ':');
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12))
		OLED_ShowString(4, 12, "ON ");
	else
		OLED_ShowString(4, 12, "OFF");
}

// ===================== 第4页: 模式选择 + 供水阈值 + 排水阈值 =====================
void OLED_Page4(void)
{
	// Line1: 模式选择:手动   4中文→像素0-63, ASCII col9, 再2中文col6-7(像素80-111)
	OLED_ShowChinese(1, 1, 18); // 模
	OLED_ShowChinese(1, 2, 19); // 式
	OLED_ShowChinese(1, 3, 38); // 选
	OLED_ShowChinese(1, 4, 39); // 择
	OLED_ShowChar(1, 9, ':');
	if (mode)
	{
		OLED_ShowChinese(1, 6, 22); // 自
		OLED_ShowChinese(1, 7, 21); // 动
	}
	else
	{
		OLED_ShowChinese(1, 6, 20); // 手
		OLED_ShowChinese(1, 7, 21); // 动
	}

	// Line3: 供水阈值:XX   4中文, ASCII col9
	OLED_ShowChinese(3, 1, 32); // 供
	OLED_ShowChinese(3, 2, 33); // 水
	OLED_ShowChinese(3, 3, 40); // 阈
	OLED_ShowChinese(3, 4, 41); // 值
	OLED_ShowChar(3, 9,  ':');
	OLED_ShowNum(3,  10, Sensorthreshold.supplyThreshold, 2);

	// Line4: 排水阈值:XX
	OLED_ShowChinese(4, 1, 35); // 排
	OLED_ShowChinese(4, 2, 33); // 水
	OLED_ShowChinese(4, 3, 40); // 阈
	OLED_ShowChinese(4, 4, 41); // 值
	OLED_ShowChar(4, 9,  ':');
	OLED_ShowNum(4,  10, Sensorthreshold.drainThreshold, 2);
}

// 设置页选择箭头(中文col8=像素112)
void OLED_ShowArrow(uint8_t sel)
{
	OLED_ShowChar(1, 15, ' '); // 清除旧箭头
	OLED_ShowChar(3, 15, ' ');
	OLED_ShowChar(4, 15, ' ');
	switch (sel)
	{
		case 1: OLED_ShowChar(1, 15, '<'); break;
		case 2: OLED_ShowChar(3, 15, '<'); break;
		case 3: OLED_ShowChar(4, 15, '<'); break;
		default: break;
	}
}

void SettingsHandle(void)
{
	if (KeyNum == KEY_2)
	{
		KeyNum = 0;
		settingsSel++;
		if (settingsSel > 3)
			settingsSel = 1;
	}

	if (KeyNum == KEY_3)
	{
		KeyNum = 0;
		switch (settingsSel)
		{
			case 1: mode = !mode; break;
			case 2:
				if (Sensorthreshold.supplyThreshold < 99)
					Sensorthreshold.supplyThreshold++;
				break;
			case 3:
				if (Sensorthreshold.drainThreshold < 99)
					Sensorthreshold.drainThreshold++;
				break;
			default: break;
		}
	}

	if (KeyNum == KEY_4)
	{
		KeyNum = 0;
		switch (settingsSel)
		{
			case 1: mode = !mode; break;
			case 2:
				if (Sensorthreshold.supplyThreshold > 1)
					Sensorthreshold.supplyThreshold--;
				break;
			case 3:
				if (Sensorthreshold.drainThreshold > 1)
					Sensorthreshold.drainThreshold--;
				break;
			default: break;
		}
	}
}

void SensorScan(void)
{
	static uint16_t last_dht11_tick = 0;
	uint8_t humi, temp;
	uint8_t raw_soil;

	// DHT11 需要 >=1s 读取间隔，带重试机制
	if (g_sys_tick_ms - last_dht11_tick >= 1000 || last_dht11_tick == 0)
	{
		last_dht11_tick = g_sys_tick_ms;

		for (u8 retry = 0; retry < 3; retry++)
		{
			if (DHT11_Read_Data(&humi, &temp))
			{
				sensorData.humi = humi;
				sensorData.temp = temp;
				break;
			}
			Delay_ms(10);
		}
	}

	DS18B20_Read_Temp(&sensorData.soilTemp);

	// 土壤湿度：低通滤波防跳变 (保留上一次90%的权重，新值占10%)
	YL69_PercentageData(&raw_soil);
	sensorData.soilHumi = (uint8_t)(((uint16_t)sensorData.soilHumi * 9 + raw_soil) / 10);

	LDR_LuxData(&sensorData.lux);
}

int main(void)
{
	ADCX_Init();
	Uart1_Init(115200);
	LDR_Init();
	YL69_Init();
	OLED_Init();
	DHT11_Init();
	Relay_Init();
	Buzzer_Init();
	LED_Init();
	Key_Init();
	Timer2_Init(9, 14398);

	Sensorthreshold.supplyThreshold = FLASH_R(FLASH_START_ADDR + 0);
	Sensorthreshold.drainThreshold  = FLASH_R(FLASH_START_ADDR + 2);
	if (Sensorthreshold.supplyThreshold > 99)
		Sensorthreshold.supplyThreshold = 30;
	if (Sensorthreshold.drainThreshold > 99)
		Sensorthreshold.drainThreshold = 70;

	OLED_Clear();
	OLED_Page1();

	while (1)
	{
		SensorScan();

		if (KeyNum == KEY_1)
		{
			KeyNum = 0;
			if (menu == 4)
			{
				FLASH_W(FLASH_START_ADDR,
					Sensorthreshold.supplyThreshold,
					Sensorthreshold.drainThreshold);
			}
			menu++;
			if (menu > 4)
				menu = 1;
			OLED_Clear();
		}

		// 手动模式下第3页：KEY3切换供水泵，KEY4切换排水泵
		if (menu == 3 && mode == 0)
		{
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_13))
					Relay_OFF(0);
				else
					Relay_ON(0);
			}
			if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12))
					Relay_OFF(1);
				else
					Relay_ON(1);
			}
		}

		switch (menu)
		{
			case 1: OLED_Page1(); break;
			case 2: OLED_Page2(); break;
			case 3: OLED_Page3(); break;
			case 4:
				OLED_Page4();
				OLED_ShowArrow(settingsSel);
				SettingsHandle();
				break;
			default: break;
		}
	}
}
