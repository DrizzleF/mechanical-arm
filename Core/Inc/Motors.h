/**
 * ============================================================
 *  Motors 模块 — 步进电机驱动
 * ============================================================
 *
 *  @硬件资源
 *    ┌──────────┬──────┬──────────┬──────────┬───────────┐
 *    │          │ 电机1│ 电机2    │ 电机3    │ ULN2003   │
 *    ├──────────┼──────┼──────────┼──────────┼───────────┤
 *    │ STEP     │ A1   │ A0       │ A6       │ —         │
 *    │ DIR      │ A5   │ A4       │ A7       │ —         │
 *    │ EN(共用) │ B9   │ B9       │ B9       │ —         │
 *    │ MS(共用) │ C13  │ C13      │ C13      │ —         │
 *    │          │ C14  │ C14      │ C14      │ —         │
 *    │          │ C15  │ C15      │ C15      │ —         │
 *    │ IN1~IN4  │ —    │ —        │ —        │ B0/B1/B2/B10│
 *    └──────────┴──────┴──────────┴──────────┴───────────┘
 *
 *  @42步进电机说明
 *    PWM 50% 占空比 → 步进驱动器 STEP 引脚
 *    频率 = 每秒脉冲数 = 转速
 *    三路电机共享频率
 *
 *  @ULN2003 说明
 *    4 相 8 拍半步驱动 (28BYJ-48)
 *    每调用一次 Step 前进一步
 * ============================================================
 */

#ifndef __MOTORS_H
#define __MOTORS_H

#include "stm32f4xx_hal.h"

#define MOTOR_1   1
#define MOTOR_2   2
#define MOTOR_3   3

#define DIR_CW    0
#define DIR_CCW   1

typedef enum {
	MS_FULL      = 0,   /* 全步         */
	MS_HALF      = 1,   /* 1/2 步       */
	MS_QUARTER   = 2,   /* 1/4 步       */
	MS_EIGHTH    = 3,   /* 1/8 步       */
	MS_SIXTEENTH = 7,   /* 1/16 步       */
} MicroStep_Mode;

/* ====== 初始化 ====== */
void Motor_Init(void);

/* ====== 42 步进电机 ====== */
void Motor_SetSpeed(uint16_t FreqHz);
void Motor_SetDir(uint8_t motor, uint8_t dir);
void Motor_Start(uint8_t motor);
void Motor_Stop(uint8_t motor);
void Motor_SetMicroStep(MicroStep_Mode mode);

/* ====== ULN2003 步进电机 ====== */
void ULN2003_StepCW(void);
void ULN2003_StepCCW(void);
void ULN2003_Stop(void);
void ULN2003_RunSteps(uint8_t dir, uint32_t steps, uint16_t delay_us);
void ULN2003_RunAngle(uint8_t angle, uint8_t dir, uint16_t speed_us);

#endif
