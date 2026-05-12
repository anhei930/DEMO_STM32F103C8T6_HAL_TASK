/**
 ****************************************************************************************************
 * @file        main.c
 * @author      LiShuo
 * @version     V1.0
 * @date        2026-01-19 徐州大雪
 * @brief       激光粉尘传感器
 * @license     Copyright (c) 2020-2032,
 ****************************************************************************************************
 * @attention
 *
 *
 ****************************************************************************************************
 */

#include "stm32f1xx_it.h"
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./SYSTEM/tasktick.h"

typedef struct
{
	uint8_t run;                // 调度标志，1：调度，0：挂起
	uint16_t timCount;          // 时间片计数值
	uint16_t timRload;          // 时间片重载值
	void (*pTaskFuncCb)(void);  // 函数指针变量，用来保存业务功能模块函数地址
} TaskComps_t;

static TaskComps_t g_taskComps[] = 
{
	/* 添加业务功能模块 */
//	{0, 20,		20,		Uart2LcdTask},
//	{0, 100,   100,		RefreshRTCTask},
//	{0, 20,		20,		WorkAppTask},
//	{0, 100,	100,	Uart2LoraTask},
//	{0, 20,		20,		ModbusTask},
//	{0, 30000,	30000,	MbSavecfgTask},
//	{0, 1000, 1000, WdgTask},
	{0, 1000,	1000,	LedTask},
};

#define TASK_NUM_MAX   (sizeof(g_taskComps) / sizeof(g_taskComps[0]))

static void TaskHandler(void)
{
	for (uint8_t i = 0; i < TASK_NUM_MAX; i++)
	{
		if (g_taskComps[i].run)                  // 判断时间片标志
		{
			g_taskComps[i].run = 0;              // 标志清零
			g_taskComps[i].pTaskFuncCb();        // 执行调度业务功能模块
		}
	}
}

/**
***********************************************************
* @brief 在定时器中断服务函数中被间接调用，设置时间片标记，
         需要定时器1ms产生1次中断
* @param
* @return 
***********************************************************
*/
static void TaskScheduleCb(void)
{
	for (uint8_t i = 0; i < TASK_NUM_MAX; i++)
	{
		if (g_taskComps[i].timCount)
		{
			g_taskComps[i].timCount--;
			if (g_taskComps[i].timCount == 0)
			{
				g_taskComps[i].run = 1;
				g_taskComps[i].timCount = g_taskComps[i].timRload;
			}
		}
	}
}

static void DrvInit(void)
{
	HAL_Init();                                 /* 初始化HAL库 */
//    sys_stm32_clock_init(RCC_PLL_MUL9);         /* 设置时钟,72M */
	sys_stm32_clock_init(RCC_PLL_MUL4);         /* 设置时钟,32M */  
	delay_init(32);                             /* 初始化延时函数 */
	led_init();                                 /* 配置STM32操作LED相关的寄存器 */
//	WdgDrvInit();		//看门狗驱动，正式使用时开启
}

static void AppInit(void)
{
	TaskScheduleCbReg(TaskScheduleCb);
}


int main(void)
{
	DrvInit();
	AppInit();
	
	while(1)
	{
		TaskHandler();
	}
}

