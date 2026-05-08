/**
 * ============================================================
 *  Delay 模块 — 阻塞延时
 *  STM32F411CEU6
 *
 *  Delay_us 使用 DWT 周期计数器，不操作 SysTick
 *  因此与 HAL_Delay 无冲突，可自由使用
 * ============================================================
 */

#include "Delay.h"

/**
 * @brief 使能 DWT 周期计数器（在 main 初始化时调用一次）
 */
void Delay_Init(void)
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT = 0;
	DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
}

/**
 * @brief 微秒级延时
 * @param xus 延时时长（us）
 */
void Delay_us(uint32_t xus)
{
	uint32_t start = DWT->CYCCNT;
	uint32_t ticks = xus * (SystemCoreClock / 1000000);   /* 96MHz → 1us = 96 ticks */

	while ((DWT->CYCCNT - start) < ticks);
}

/**
 * @brief 毫秒级延时
 */
void Delay_ms(uint32_t xms)
{
	HAL_Delay(xms);
}
