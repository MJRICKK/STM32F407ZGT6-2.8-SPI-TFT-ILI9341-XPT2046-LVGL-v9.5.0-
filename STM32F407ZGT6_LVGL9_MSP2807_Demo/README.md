# STM32F407ZGT6 + MSP2807 (2.8" SPI TFT ILI9341 + XPT2046) + LVGL v9.5 移植案例工程

本工程为基于 **VS Code + STM32CubeMX (CMake) + STM32CubeCLT + HAL 库** 的完整可编译 LVGL v9.5 移植案例，严格对应桌面《STM32F407ZGT6与2.8寸TFT屏幕LVGL移植与实战指南.pdf》中的硬件接线与配置参数。

## 1. 硬件环境与核心特性

- **主控开发板**：DevEBox / mcudev STM32F407ZGT6 核心板（外部高速晶振 **HSE = 8 MHz**，`SYSCLK = 168 MHz`）
- **显示/触摸模块**：MSP2807 2.8 寸 SPI TFT 模组（液晶面板 `QD-TFT2803`，驱动 IC `ILI9341V`，电阻触摸 IC `XPT2046`，分辨率 `320 × 240` 横屏 RGB565）
- **双路硬件 SPI + DMA 零冲突架构**：
  - `SPI1`（`PA5/PA6/PA7`，`42 MHz`）+ `DMA2_Stream3`（Channel 3）驱动 `ILI9341`，支持 `5.25 MHz` 低速安全读回 `0xD3 -> 0x9341` 芯片 ID 后自动切换 `42 MHz` 高速刷屏；
  - `SPI2`（`PB10/PC2/PC3`，`1.3125 MHz`）驱动 `XPT2046`，**精准避开开发板板载 `W25Q16` Flash 占用的 `PB14 (F_CS)` 与 `PB15 (Q2 三极管负载)`**；
  - `TIM3_CH3`（`PB0`，`1 kHz PWM`）实现屏幕背光 `5% ~ 100%` 无级调光；
  - `USART1`（`PA9/PA10`，`115200 8N1`）重定向 `printf` 与 `LV_LOG`，支持浮点格式化输出（`-u _printf_float`）。
- **STM32F407 双区 RAM 最优分配**：
  - **Main SRAM (`0x20000000`, `128 KB`)**：存放 LVGL 局部双缓冲区 `2 × 320 × 40 × 2 = 51.2 KB`（供 `DMA2_Stream3` 高速读取）；
  - **CCMRAM (`0x10000000`, `64 KB`)**：通过 `.ccmram` 段与 `LV_ATTRIBUTE_LARGE_RAM_ARRAY` 存放 LVGL `60 KB` 动态对象堆（D-Bus 零等待周期访问）。

## 2. 引脚快速对照表

| MSP2807 排针 (J2) | 模块丝印    | STM32F407ZGT6 引脚                                | 开发板排针位置  | 外设功能 / 模式              |
| :---------------- | :---------- | :------------------------------------------------ | :-------------- | :--------------------------- |
| Pin 1             | `VCC`       | `3V3`（背面 `J1` 焊点需短接）或 `5V`（`J1` 断开） | 右侧 `J2-59/60` | 电源输入                     |
| Pin 2             | `GND`       | `GND`                                             | 右侧 `J2-55`    | 共地                         |
| Pin 3             | `CS`        | `PC5`                                             | 右侧 `J2-34`    | `GPIO_Output` (`LCD_CS`)     |
| Pin 4             | `RESET`     | `PA4`                                             | 右侧 `J2-27`    | `GPIO_Output` (`LCD_RST`)    |
| Pin 5             | `DC`        | `PC4`                                             | 右侧 `J2-31`    | `GPIO_Output` (`LCD_DC`)     |
| Pin 6             | `SDI(MOSI)` | `PA7`                                             | 右侧 `J2-32`    | `SPI1_MOSI` (`AF5` + DMA)    |
| Pin 7             | `SCK`       | `PA5`                                             | 右侧 `J2-30`    | `SPI1_SCK` (`AF5`, 42MHz)    |
| Pin 8             | `LED`       | `PB0`                                             | 右侧 `J2-33`    | `TIM3_CH3` (`AF2`, 1kHz PWM) |
| Pin 9             | `SDO(MISO)` | `PA6`                                             | 右侧 `J2-29`    | `SPI1_MISO` (`AF5`, 读ID4)   |
| Pin 10            | `T_CLK`     | `PB10`                                            | 右侧 `J2-54`    | `SPI2_SCK` (`AF5`, 1.31MHz)  |
| Pin 11            | `T_CS`      | `PC0`                                             | 右侧 `J2-19`    | `GPIO_Output` (`TP_CS`)      |
| Pin 12            | `T_DIN`     | `PC3`                                             | 右侧 `J2-24`    | `SPI2_MOSI` (`AF5`)          |
| Pin 13            | `T_DO`      | `PC2`                                             | 右侧 `J2-21`    | `SPI2_MISO` (`AF5`)          |
| Pin 14            | `T_IRQ`     | `PC1`                                             | 右侧 `J2-22`    | `GPIO_Input` (上拉, 低有效)  |

## 3. VS Code 编译、烧录与调试步骤

1. 使用 **VS Code** 打开本文件夹 `STM32F407ZGT6_LVGL9_MSP2807_Demo`。
2. 确保已安装 **STM32CubeCLT**（如 `D:\STM32\STM32CubeCLT`）及 **STM32 VS Code Extension** / **CMake Tools**。
3. **一键编译**：按 `Ctrl + Shift + B`（或底部状态栏点击 `Build`），自动生成：
   - `build/Debug/STM32F407ZGT6_LVGL9_MSP2807.elf`
   - `build/Debug/STM32F407ZGT6_LVGL9_MSP2807.hex`
   - `build/Debug/STM32F407ZGT6_LVGL9_MSP2807.bin`
4. **命令行编译**（PowerShell）：
   ```powershell
   cmake --preset Debug
   cmake --build --preset Debug -j8
   ```
5. **一键烧录与调试**：连接 ST-Link（`PA13=SWDIO`, `PA14=SWCLK`, `GND`, `3V3`），按 `F5` 启动 `STM32Cube: ST-LINK Debug (SWD)`，或在终端运行任务 `Flash: STM32CubeProgrammer (SWD)`。

## 4. 案例界面功能说明

- **Tab 1 (`STM32 HW`)**：实时显示主频与 `PA6` 硬件读回的 `ILI9341 ID (0x9341)`、触摸坐标与原始 ADC 值；支持开关控制开发板 `LED0 (PF9)`、`LED1 (PF10)`，以及滑块调节 `PB0` 背光 PWM 占空比。
- **Tab 2 (`Obs` / `观察者`)**：移植自您 PC 模拟器工程 `user_home.c`，演示 `lv_subject_t` 浮点观察者双向绑定、`noto_sans_sc_16` 自定义中文字体及中英文实时切换（已针对 `320×240` 横屏重排布局）。
- **Tab 3 (`Touch Cal`)**：提供实时触控红点轨迹预览与 **四点十字准星在线校准**（校准结果实时应用并通过 `USART1` 打印 `xfac/xoff/yfac/yoff` 参数）。
