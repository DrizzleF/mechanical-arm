/**
 * ============================================================
 *  Delay 模块 — 阻塞延时
 *  STM32F411CEU6
 *
 *  Delay_us: DWT 周期计数器（不占用 SysTick，与 HAL_Delay 无冲突）
 *  Delay_ms: HAL_Delay() 包装
 * ============================================================
 */

#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f4xx_hal.h"

void Delay_Init(void);
void Delay_us(uint32_t xus);
void Delay_ms(uint32_t xms);

#endif
