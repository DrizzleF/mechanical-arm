/**
 * ============================================================
 *  PWM 模块 — 步进电机脉冲生成
 * ============================================================
 *
 *  @硬件资源
 *    ┌──────────┬──────┬─────────────────────┐
 *    │ 定时器   │ 引脚 │ 用途               │
 *    ├──────────┼──────┼─────────────────────┤
 *    │ TIM2 CH2 │ A1   │ 电机1 STEP          │
 *    │ TIM2 CH1 │ A0   │ 电机2 STEP          │
 *    │ TIM3 CH1 │ A6   │ 电机3 STEP          │
 *    └──────────┴──────┴─────────────────────┘
 *
 *  @频率计算
 *    时钟 96MHz:  PSC=96-1, ARR=1000-1 → 1kHz 默认
 *    时钟 100MHz: PSC=100-1, ARR=1000-1 → 1kHz 默认
 *    频率范围 100Hz~20kHz, 占空比 50%
 *
 *  @注意
 *    GPIO AF 映射: TIM2→AF1, TIM3→AF2
 *    新建模块需在 Keil 工程中手动添加 pwm.c
 * ============================================================
 */

#ifndef __PWM_H
#define __PWM_H

#include "stm32f4xx_hal.h"

void PWM_Init(void);
void PWM_SetFreq(uint16_t FreqHz);
void PWM_Start1(void);
void PWM_Start2(void);
void PWM_Start3(void);
void PWM_Stop1(void);
void PWM_Stop2(void);
void PWM_Stop3(void);

#endif
