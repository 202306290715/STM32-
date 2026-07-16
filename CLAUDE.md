# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

农田节水灌溉 (Field Water-Saving Irrigation) — an STM32F103C8-based embedded IoT controller for smart agricultural irrigation. It reads environmental sensors, displays data on an OLED, controls relays (water pump + fan), and syncs to the Gizwits (机智云) cloud platform via a WiFi module.

- **MCU**: STM32F103C8 (Cortex-M3, 64KB Flash @ 0x08000000, 20KB RAM @ 0x20000000)
- **IDE**: Keil MDK uVision V5, ARMCC V5.06 (NOT ARMCLANG/AC6)
- **SDK**: STM32F10x Standard Peripheral Library V3.5.0 (NOT HAL)
- **Cloud**: Gizwits IoT platform via USART2 (WiFi module, 9600 baud)

## Build

Open `Project.uvprojx` in Keil MDK uVision V5 and click **Build (F7)**. There is no Makefile or CLI build.

Key build settings:
- Preprocessor define: `USE_STDPERIPH_DRIVER`
- Include paths: `.\Start;.\User;.\Library;.\Hardware;.\System;.\Gizwits;.\Utils`
- Startup file: `Start/startup_stm32f10x_md.s` (medium-density device)
- Output: `Objects/Project` (ELF/AXF); no `.hex` by default (enable in Options → Output)
- Flash/Download: `UL2CM3` via ST-Link/DAP-Link

`keilkill.bat` cleans build artifacts (`.o`, `.obj`, `.lst`, `.map`, `.axf` etc.) across the project tree.

## Architecture

### Layer Stack (bottom-up)

```
Start/          CMSIS + startup code (core_cm3, system_stm32f10x, vector table)
Library/        STM32 SPL peripheral drivers (gpio, usart, tim, adc, i2c, spi, dma, flash, iwdg, rcc…)
System/         MCU-level abstractions built on SPL — Delay, ADCX, Flash R/W, IWDG, TIM2/3, Usart
Hardware/       Per-device drivers — DHT11, DS18B20, YL-69, LDR, OLED, Relay, Buzzer, LED, Key
Gizwits/        Gizwits cloud protocol stack (protocol parsing, event dispatch, data point mapping)
Utils/          Common utilities — ring buffer, MD5, data point serialization helpers
User/           Application entry (main.c) + config (stm32f10x_conf.h)
```

### Data Flow

1. **Sensor reading** (`SensorScan()` in main.c): DHT11 → air temp/humidity, DS18B20 → soil temp, YL-69 (via ADC) → soil moisture %, LDR (via ADC) → lux
2. **Display**: OLED shows 3 pages cycled by key presses — page1 (system status + lux), page2 (all 4 sensor readings), settings page (threshold configuration)
3. **Control**: Two modes — `mode=0` (manual, cloud/app control) and `mode=1` (automatic, threshold-based). Relays, LED, and buzzer are driven accordingly in `System/TIM2.c` auto-control logic.
4. **Cloud sync**: `userHandle()` copies sensor data into `currentDataPoint` each loop iteration; `gizwitsHandle()` communicates with the WiFi module over USART2. Cloud-to-device commands arrive as events in `gizwitsEventProcess()`.

### Timers & Interrupts

- **TIM2** — 2ms period. In its ISR: key scanning + auto-control logic (relay/LED/buzzer based on thresholds when `mode=1`).
- **TIM3** — 1ms period. Drives `gizTimerMs()` for the Gizwits protocol tick.
- **IWDG** — 10s independent watchdog. Reloaded in the main `while(1)` loop.
- **USART2** — WiFi module communication at 9600 baud. In its ISR, received bytes are fed into `gizPutData()`.

### Flash Storage for Thresholds

Sensor thresholds are stored at `0x0801F000` (last 4KB flash page) using the functions in `System/Flash.c`. Layout (half-words):

| Offset | Field       | Default |
|--------|-------------|---------|
| +0     | CO2 (reserved) | —    |
| +2     | lux         | 3000    |
| +4     | air temp    | 30      |
| +6     | air humidity| 60      |
| +8     | soil temp   | 25      |
| +10    | soil humidity| 40     |

Defaults are applied when Flash reads 0xFFFF (erased state). Thresholds are written on exiting the settings page (KEY2 press).

### Key Bindings

| Key  | Role                          |
|------|-------------------------------|
| KEY1 | Page switch / setting select  |
| KEY2 | Page switch / exit settings   |
| KEY3 | Increment value in settings   |
| KEY4 | Decrement value in settings   |

### UART Allocation

| UART   | Baud   | Purpose              |
|--------|--------|----------------------|
| USART1 | 115200 | Debug / printf       |
| USART2 | 9600   | WiFi module (Gizwits)|
