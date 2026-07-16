#ifndef __SENSORMODULES_H_
#define __SENSORMODULES_H_

#include "stm32f10x.h"

// 传感器模块的数据结构
typedef struct
{
	uint8_t humi;         // 空气湿度值
	uint8_t temp;         // 空气温度值
	uint8_t soilHumi;     // 土壤湿度值
	float soilTemp;       // 土壤温度值
	uint16_t lux;         // 光照强度值
	uint16_t CO2;         // 二氧化碳浓度(ppm)值

} SensorModules;

// 传感器阈值的数据结构
typedef struct
{
	uint8_t supplyThreshold;   // 供水阈值（土壤湿度下限，低于此值供水）
	uint8_t drainThreshold;    // 排水阈值（土壤湿度上限，高于此值排水）
	uint8_t reserved1;
	uint8_t reserved2;
	uint16_t reserved3;
	uint16_t reserved4;

} SensorThresholdValue;

// 传感器模块的结构体变量
extern SensorModules sensorData;

// 传感器阈值结构体变量
extern SensorThresholdValue Sensorthreshold;

#endif // __SENSORMODULES_H_
