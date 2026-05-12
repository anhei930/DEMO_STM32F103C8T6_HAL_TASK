# STM32F103C8T6 HAL 模板项目

基于 STM32 HAL 库的 STM32F103C8T6 初始化模板项目，主频 32MHz，包含时间片轮询调度器。

## 项目特性

- **主控芯片**: STM32F103C8T6 (ARM Cortex-M3)
- **系统主频**: 32MHz (HSE 8MHz × PLL_MUL4)
- **HAL库版本**: STM32F1xx HAL Driver
- **开发环境**: Keil MDK-ARM (UV5)
- **任务调度**: 时间片轮询调度器 (1ms 定时中断)

## 项目结构

```
STM32F103C8T6_HAL_Task/
├── Drivers/                    # 驱动层
│   ├── BSP/                   # 板级支持包
│   │   └── LED/               # LED 驱动模块
│   ├── CMSIS/                 # CMSIS 核心库
│   ├── STM32F1xx_HAL_Driver/  # STM32 HAL 驱动
│   └── SYSTEM/                # 系统模块
│       ├── delay/             # 延时函数
│       ├── sys/               # 系统时钟配置
│       ├── usart/             # 串口驱动
│       └── tasktick.c/h       # 任务调度核心
├── Middlewares/               # 中间件 (预留)
├── Projects/
│   └── MDK-ARM/               # Keil MDK 项目文件
├── User/                      # 用户应用代码
│   ├── main.c                 # 主函数入口
│   ├── stm32f1xx_hal_conf.h   # HAL 配置文件
│   └── stm32f1xx_it.c/h       # 中断服务函数
└── Output/                    # 编译输出文件
```

## 核心功能

### 1. 时间片轮询调度器

系统基于 SysTick 1ms 定时中断实现时间片轮询调度：

```c
typedef struct {
    uint8_t run;                // 调度标志，1：调度，0：挂起
    uint16_t timCount;          // 时间片计数值
    uint16_t timRload;          // 时间片重载值 (ms)
    void (*pTaskFuncCb)(void);  // 任务回调函数指针
} TaskComps_t;
```

### 2. 任务注册示例

在 `main.c` 中注册业务任务：

```c
static TaskComps_t g_taskComps[] = {
    {0, 1000, 1000, LedTask},   // LED 闪烁任务，周期 1000ms
    // {0, 20, 20, Uart2LcdTask},   // 示例：串口任务，周期 20ms
    // {0, 100, 100, RefreshRTCTask}, // 示例：RTC刷新任务，周期 100ms
};
```

### 3. LED 驱动

- **LED0**: PA8 引脚，推挽输出
- 提供 `led_init()` 初始化函数和 `LED0(x)` 宏定义

## 硬件资源配置

| 资源 | 配置 | 说明 |
|------|------|------|
| 系统时钟 | 32MHz | HSE 8MHz × 4 |
| SysTick | 1ms 中断 | 任务调度时基 |
| LED0 | PA8 | 推挽输出，上拉 |

## 编译与调试

### 环境要求

- Keil MDK-ARM Version 5.x
- STM32F1xx HAL Library
- J-Link / ST-Link 调试器

### 编译步骤

1. 打开 `Projects/MDK-ARM/atk_f103.uvprojx`
2. 选择目标配置：`LED_STM32F103C8_1.0.0`
3. 点击 `Build` 按钮编译项目
4. 编译输出位于 `Output/` 目录

### 烧录运行

1. 连接调试器到开发板
2. 在 Keil 中选择调试器（J-Link/ST-Link）
3. 点击 `Download` 下载程序
4. 点击 `Start/Stop Debug Session` 开始调试

## 代码说明

### 主函数流程

```
main()
    ├── DrvInit()          // 硬件驱动初始化
    │   ├── HAL_Init()
    │   ├── sys_stm32_clock_init(RCC_PLL_MUL4)  // 32MHz
    │   ├── delay_init(32)
    │   └── led_init()
    ├── AppInit()          // 应用初始化
    │   └── TaskScheduleCbReg(TaskScheduleCb)
    └── while(1)           // 主循环
        └── TaskHandler()  // 任务调度
```

### 任务调度机制

1. **SysTick 中断 (1ms)**: 调用 `TaskScheduleCb()`，递减各任务计数器
2. **计数器归零时**: 设置任务的 `run` 标志为 1
3. **主循环**: 检查 `run` 标志，执行对应任务函数

## 扩展指南

### 添加新任务

1. 在 `g_taskComps` 数组中添加任务结构体
2. 实现任务回调函数
3. 设置合适的时间片周期（timRload）

### 修改系统主频

#### 1. 修改位置

主频配置位于 `User/main.c` 的 `DrvInit()` 函数中：

```c
static void DrvInit(void)
{
    HAL_Init();                                  /* 初始化HAL库 */
    sys_stm32_clock_init(RCC_PLL_MUL4);         /* 设置时钟, 32M */  
    delay_init(32);                              /* 初始化延时函数 */
    led_init();                                  /* 配置LED */
}
```

#### 2. 时钟计算公式

系统主频 = HSE × PLL_MUL

- **HSE**: 外部晶振频率，默认 8MHz
- **PLL_MUL**: PLL 倍频系数

#### 3. 支持的主频配置

| 主频 | PLL_MUL 参数 | 配置代码 |
|------|-------------|----------|
| 32MHz | `RCC_PLL_MUL4` | `sys_stm32_clock_init(RCC_PLL_MUL4); delay_init(32);` |
| 48MHz | `RCC_PLL_MUL6` | `sys_stm32_clock_init(RCC_PLL_MUL6); delay_init(48);` |
| 56MHz | `RCC_PLL_MUL7` | `sys_stm32_clock_init(RCC_PLL_MUL7); delay_init(56);` |
| **72MHz** | `RCC_PLL_MUL9` | `sys_stm32_clock_init(RCC_PLL_MUL9); delay_init(72);` |

#### 4. 修改为 72MHz 的步骤

**步骤 1**: 打开 `User/main.c` 文件

**步骤 2**: 修改 `DrvInit()` 函数：

```c
static void DrvInit(void)
{
    HAL_Init();                                  /* 初始化HAL库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);         /* 设置时钟, 72M */  
    delay_init(72);                              /* 初始化延时函数，参数需与主频一致 */
    led_init();                                  /* 配置LED */
}
```

**步骤 3**: 重新编译项目

> **注意**: STM32F103C8T6 最高支持 72MHz 主频，超频使用可能导致不稳定。

#### 5. 相关文件说明

| 文件 | 说明 |
|------|------|
| `Drivers/SYSTEM/sys/sys.c` | 时钟初始化函数 `sys_stm32_clock_init()` 实现 |
| `Drivers/SYSTEM/delay/delay.c` | 延时函数 `delay_init()` 实现 |
| `stm32f1xx_hal_conf.h` | HAL 库时钟相关配置 |

#### 6. FLASH 等待周期配置

当主频超过 24MHz 时，需要调整 FLASH 等待周期（Latency），否则可能导致程序运行异常。

**修改位置**: `Drivers/SYSTEM/sys/sys.c`

```c
// 72MHz 配置（主频 > 48MHz）
ret = HAL_RCC_ClockConfig(&rcc_clk_init, FLASH_LATENCY_2);

// 32MHz 配置（主频 <= 48MHz）
ret = HAL_RCC_ClockConfig(&rcc_clk_init, FLASH_LATENCY_1);
```

**FLASH 等待周期选择表**:

| 主频范围 | FLASH 等待周期 | 参数 |
|---------|---------------|------|
| 0-24MHz | 0 WS | `FLASH_LATENCY_0` |
| 24-48MHz | 1 WS | `FLASH_LATENCY_1` |
| 48-72MHz | 2 WS | `FLASH_LATENCY_2` |

**修改为 72MHz 时的完整 sys.c 修改**:

```c
void sys_stm32_clock_init(uint32_t plln)
{
    HAL_StatusTypeDef ret = HAL_ERROR;
    RCC_OscInitTypeDef rcc_osc_init = {0};
    RCC_ClkInitTypeDef rcc_clk_init = {0};

    rcc_osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    rcc_osc_init.HSEState = RCC_HSE_ON;
    rcc_osc_init.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    rcc_osc_init.PLL.PLLState = RCC_PLL_ON;
    rcc_osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    rcc_osc_init.PLL.PLLMUL = plln;
    ret = HAL_RCC_OscConfig(&rcc_osc_init);

    if (ret != HAL_OK) { while (1); }

    rcc_clk_init.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | 
                              RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
    rcc_clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    rcc_clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
    rcc_clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
    rcc_clk_init.APB2CLKDivider = RCC_HCLK_DIV1;
    
    // 72MHz 需要设置为 FLASH_LATENCY_2
    ret = HAL_RCC_ClockConfig(&rcc_clk_init, FLASH_LATENCY_2);  

    if (ret != HAL_OK) { while (1); }
}
```

## 注意事项

1. 确保 HSE 外部晶振为 8MHz
2. 任务回调函数应尽量短，避免阻塞主循环
3. 如需使用看门狗，取消 `WdgDrvInit()` 注释

## 许可证

本项目基于 STMicroelectronics HAL 库，遵循 BSD-3-Clause 许可证。

---

**Author**: LiShuo  
**Version**: V1.0  
**Date**: 2026-01-19