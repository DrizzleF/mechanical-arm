/**
 * ============================================================
 *  Key 模块 — 按键扫描
 *  STM32F411CEU6, B12/B13, 上拉输入
 * ============================================================
 */

#ifndef __KEY_H
#define __KEY_H

#include "stm32f4xx_hal.h"

void    Key_Init(void);
uint8_t Key1_Pressed(void);
uint8_t Key2_Pressed(void);

#endif
