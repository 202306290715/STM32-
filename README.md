# 🌾 田间智能节水灌溉系统 (Smart Field Irrigation System)

> 基于 STM32F103C8 的嵌入式物联网灌溉控制器 —— 毕业设计 / 简历作品

[![MCU](https://img.shields.io/badge/MCU-STM32F103C8-blue)](https://www.st.com)
[![IDE](https://img.shields.io/badge/IDE-Keil%20MDK%20V5-green)](https://www.keil.com)
[![SDK](https://img.shields.io/badge/SDK-SPL%20V3.5.0-orange)](https://www.st.com)
[![Language](https://img.shields.io/badge/Language-C-lightgrey)]()

---

## 📖 项目简介 / Project Overview

本项目设计并实现了一套**田间智能节水灌溉系统**，以 STM32F103C8T6 为核心控制器，集成多种环境传感器（空气温湿度、土壤温湿度、光照强度），通过 0.96" OLED 显示屏实现本地人机交互，支持**手动/自动**双模式灌溉控制，并具备阈值掉电存储功能。

系统适用于温室大棚、农田灌溉等场景，通过实时监测环境参数，自动控制供水泵与排水泵的启停，实现**精准灌溉、节约用水**的目标。

> This project implements a **Smart Field Water-Saving Irrigation System** based on the STM32F103C8T6 microcontroller. It integrates multiple environmental sensors, features manual/automatic dual-mode relay control for water pumps, and stores threshold settings in on-chip Flash memory.

---

## ✨ 功能特性 / Features

| 功能 | 描述 |
|------|------|
| 🌡️ **环境监测** | DHT11 采集空气温湿度，DS18B20 采集土壤温度，YL-69 采集土壤湿度，LDR 采集光照强度 |
| 📺 **OLED 显示** | 4 页菜单：欢迎页 → 空气参数 → 土壤参数&水泵状态 → 阈值设置，按键翻页 |
| 🎮 **双模式控制** | **手动模式**：按键直接控制水泵；**自动模式**：根据阈值自动启停水泵和风扇 |
| 💾 **Flash 存储** | 阈值参数存储在 STM32 片内 Flash 末页（0x0801F000），掉电不丢失 |
| 🔊 **声光告警** | 蜂鸣器 + LED 指示异常状态 |
| 🔄 **低通滤波** | 土壤湿度采集采用指数加权滑动平均，抑制瞬时波动 |
| 🔁 **DHT11 重试** | 传感器读取失败自动重试 3 次，确保数据可靠 |
| 🛡️ **看门狗** | IWDG 独立看门狗（10s），系统异常自动复位 |
| 🌐 **云平台扩展** | 硬件预留 USART2 WiFi 模块接口（机智云协议） |

---

## 🧱 硬件组成 / Hardware

| 模块 | 型号 | 接口 |
|------|------|------|
| 主控 MCU | STM32F103C8T6 (Cortex-M3, 72MHz) | — |
| 空气温湿度 | DHT11 数字传感器 | GPIO PA0 |
| 土壤温度 | DS18B20 单总线数字传感器 | GPIO PA1 |
| 土壤湿度 | YL-69 模拟量输出 | ADC1 CH1 (PA1) |
| 光照强度 | LDR 光敏电阻 | ADC1 CH0 (PA0) |
| 显示 | 0.96" OLED 128x64 (I²C) | I2C1 (PB6/PB7) |
| 供水继电器 | 5V 单路继电器模块 | GPIO PB13 |
| 排水/风扇继电器 | 5V 单路继电器模块 | GPIO PB12 |
| 蜂鸣器 | 有源蜂鸣器 | GPIO PA2 |
| LED | 状态指示灯 ×2 | GPIO PA4/PA5 |
| 按键 | 4 键 (KEY1~KEY4) | GPIO PA7/PB0/PB1/PB10 |
| 调试串口 | USART1 (115200 baud) | PA9(TX)/PA10(RX) |
| WiFi 接口 | USART2 (9600 baud) | PA2(TX)/PA3(RX) |

---

## 🏗️ 软件架构 / Software Architecture

```
Start/          CMSIS + 启动文件 (core_cm3, system_stm32f10x, 中断向量表)
Library/        STM32 SPL V3.5.0 标准外设驱动 (gpio, usart, tim, adc, i2c, spi…)
System/         MCU 级抽象层 —— Delay, ADCX, Flash R/W, IWDG, TIM2/3, Usart
Hardware/       设备驱动层 —— DHT11, DS18B20, YL-69, LDR, OLED, Relay, Buzzer, LED, Key
User/           应用层入口 (main.c) + 中断服务 (stm32f10x_it.c)
```

### 数据流

```
传感器扫描 (SensorScan)
    │
    ├── DHT11  →  空气温湿度
    ├── DS18B20 → 土壤温度
    ├── YL-69 (ADC) → 土壤湿度
    └── LDR (ADC) → 光照强度
            │
            ▼
      OLED 显示 (4页菜单)
      TIM2 自动控制逻辑 (mode=1 时阈值触发继电器/蜂鸣器/LED)
```

### 定时器资源

| 定时器 | 周期 | 用途 |
|--------|------|------|
| TIM2 | 2ms | 按键扫描 + 自动控制逻辑 |
| TIM3 | 1ms | 系统滴答时钟 |
| IWDG | 10s | 独立看门狗 |

### Flash 阈值存储 (0x0801F000)

| 偏移 | 字段 | 默认值 |
|------|------|--------|
| +0 | 供水阈值 | 30 |
| +2 | 排水阈值 | 70 |

---

## 🔧 构建与烧录 / Build & Flash

### 环境要求

- **IDE**: Keil MDK uVision V5
- **编译器**: ARMCC V5.06 (ARM Compiler 5)
- **SDK**: STM32F10x Standard Peripheral Library V3.5.0
- **烧录器**: ST-Link / DAP-Link

### 编译步骤

1. 打开 `Project.uvprojx`
2. 确认编译选项：预定义宏 `USE_STDPERIPH_DRIVER`，包含路径包含 `Start;User;Library;Hardware;System`
3. 点击 **Build (F7)** 编译
4. 编译产物在 `Objects/` 目录
5. 点击 **Download (F8)** 烧录到芯片

### 清理编译产物

```bash
.\keilkill.bat
```

---

## 🎮 按键操作说明

| 按键 | 功能 |
|------|------|
| **KEY1** | 翻页 / 设置项选择 |
| **KEY2** | 翻页 / 退出设置（保存阈值到Flash） |
| **KEY3** | 设置页数值+ / 手动模式切换水泵 |
| **KEY4** | 设置页数值- / 手动模式切换水泵 |

---

## 📸 效果展示 / Screenshots

> 📷 建议在此处添加以下照片（放入 `docs/images/` 目录）：
>
> - 硬件实物连接图
> - OLED 四页菜单显示效果
> - 传感器模块特写
> - 系统整体工作照

| 页面 | 内容 |
|------|------|
| 第1页 | 山东农业大学 + 田间智能灌溉系统（欢迎页） |
| 第2页 | 空气温度、空气湿度、光照强度 |
| 第3页 | 土壤温度、土壤湿度、供水泵状态、排水泵状态 |
| 第4页 | 模式选择（手动/自动）、供水阈值、排水阈值 |

---

## 📂 项目结构

```
Project/
├── Start/              # CMSIS + 启动文件
│   ├── startup_stm32f10x_md.s  # 启动汇编 (中等容量设备)
│   ├── core_cm3.c/h
│   ├── system_stm32f10x.c/h
│   └── stm32f10x.h
├── Library/            # STM32 SPL 标准外设库 V3.5.0
│   └── stm32f10x_*.c/h  (gpio, usart, tim, adc, i2c, spi, dma…)
├── System/             # MCU 抽象层
│   ├── Delay.c/h       # 延时
│   ├── ADCX.c/h        # ADC 封装
│   ├── Flash.c/h       # 片内 Flash 读写
│   ├── TIM2.c/h        # 定时器2 (按键+自动控制)
│   └── Usart.c/h       # 串口封装
├── Hardware/           # 设备驱动层
│   ├── DHT11.c/h       # 空气温湿度传感器
│   ├── DS18B20.c/h     # 土壤温度传感器
│   ├── YL_69.c/h       # 土壤湿度传感器
│   ├── LDR.c/h         # 光照传感器
│   ├── OLED.c/h        # OLED 128x64 显示屏
│   ├── OLED_Font.h     # 中文字库
│   ├── Relay.c/h       # 继电器驱动
│   ├── Buzzer.c/h      # 蜂鸣器
│   ├── LED.c/h         # LED
│   ├── Key.c/h         # 按键
│   └── SensorModules.h # 传感器数据结构
├── User/               # 应用层
│   ├── main.c          # 主程序入口
│   ├── stm32f10x_it.c/h # 中断服务
│   └── stm32f10x_conf.h # SPL 配置头文件
├── DebugConfig/        # 调试配置
├── Project.uvprojx     # Keil 工程文件
├── keilkill.bat        # 编译产物清理脚本
├── CLAUDE.md           # AI 助手项目说明
├── .gitignore
└── README.md
```

---

## 🧪 技术亮点 / Technical Highlights

1. **双模式控制架构**：手动/自动模式无缝切换，自动模式下基于多传感器阈值综合判断，实现智能灌溉决策
2. **传感器数据滤波**：土壤湿度采用 `new = 0.9×old + 0.1×raw` 低通滤波，有效抑制 ADC 采样噪声
3. **DHT11 容错机制**：单总线传感器读取失败自动重试 3 次，保障数据可靠性
4. **Flash 模拟 EEPROM**：利用 STM32 片内 Flash 末页存储用户阈值，掉电不丢失，无需外置 EEPROM
5. **模块化分层架构**：Start → Library → System → Hardware → User 五层结构，职责清晰，易于移植
6. **看门狗守护**：独立看门狗 10s 超时，确保系统长期稳定运行
7. **预留云平台接口**：USART2 硬件接口 + 机智云协议栈预留，具备物联网扩展能力

---

## 📝 未来改进 / TODO

- [ ] 完善机智云 Wi-Fi 模块接入，实现远程监控与 App 控制
- [ ] 添加 LoRa/4G 无线通信模块，适配大田场景
- [ ] 增加 SD 卡模块，实现历史数据记录
- [ ] 加入 RTC 模块，支持定时灌溉策略
- [ ] 低功耗优化（休眠 + RTC 唤醒）
- [ ] PCB 设计，替代面包板原型

---

## 👤 关于作者 / About

- **学校**: 山东农业大学
- **项目类型**: 本科毕业设计
- **方向**: 嵌入式系统 / 物联网 / 智慧农业

---

## 📄 开源协议 / License

[MIT License](LICENSE)

---

*⚡ 该项目展示了嵌入式系统开发全流程：硬件选型 → 驱动编写 → 系统集成 → 人机交互 → 控制算法。适合作为嵌入式/物联网方向求职作品。*
