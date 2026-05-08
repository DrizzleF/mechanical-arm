/**
 * ============================================================
 *  PWM 模块 — 步进电机脉冲生成
 *  STM32F411CEU6, HAL, TIM2+TIM3
 *
 *  电机1: TIM2_CH2 → A1 (AF1)
 *  电机2: TIM2_CH1 → A0 (AF1)
 *  电机3: TIM3_CH1 → A6 (AF2)
 *
 *  PSC=96-1 → 计数时钟 1MHz (96MHz/96)
 *  ARR 可变 → 100Hz~20kHz
 *  占空比 50%（步进驱动器 STEP 引脚要求）
 * ============================================================
 */

#include "pwm.h"

static TIM_HandleTypeDef htim2;
static TIM_HandleTypeDef htim3;
static uint16_t motor_arr = 1000 - 1;   /* 默认 1kHz */

void PWM_Init(void)
{
	/* ===== TIM2: A0(CH1) + A1(CH2) ===== */

	__HAL_RCC_TIM2_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitTypeDef sGPIO = {0};
	sGPIO.Pin       = GPIO_PIN_0 | GPIO_PIN_1;
	sGPIO.Mode      = GPIO_MODE_AF_PP;
	sGPIO.Pull      = GPIO_NOPULL;
	sGPIO.Speed     = GPIO_SPEED_FREQ_HIGH;
	sGPIO.Alternate = GPIO_AF1_TIM2;
	HAL_GPIO_Init(GPIOA, &sGPIO);

	htim2.Instance               = TIM2;
	htim2.Init.Prescaler         = 96 - 1;         /* 96MHz / 96 = 1MHz */
	htim2.Init.CounterMode       = TIM_COUNTERMODE_UP;
	htim2.Init.Period            = motor_arr;
	htim2.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.RepetitionCounter = 0;
	htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	HAL_TIM_PWM_Init(&htim2);

	TIM_OC_InitTypeDef sOC = {0};
	sOC.OCMode     = TIM_OCMODE_PWM1;
	sOC.Pulse      = motor_arr / 2;                /* 50% 占空比 */
	sOC.OCPolarity = TIM_OCPOLARITY_HIGH;
	sOC.OCFastMode = TIM_OCFAST_DISABLE;

	HAL_TIM_PWM_ConfigChannel(&htim2, &sOC, TIM_CHANNEL_1);  /* CH1 → A0 → 电机2 */
	HAL_TIM_PWM_ConfigChannel(&htim2, &sOC, TIM_CHANNEL_2);  /* CH2 → A1 → 电机1 */

	/* ===== TIM3: A6(CH1) ===== */

	__HAL_RCC_TIM3_CLK_ENABLE();

	sGPIO.Pin       = GPIO_PIN_6;
	sGPIO.Alternate = GPIO_AF2_TIM3;
	HAL_GPIO_Init(GPIOA, &sGPIO);

	htim3.Instance               = TIM3;
	htim3.Init.Prescaler         = 96 - 1;         /* 96MHz / 96 = 1MHz */
	htim3.Init.CounterMode       = TIM_COUNTERMODE_UP;
	htim3.Init.Period            = motor_arr;
	htim3.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
	htim3.Init.RepetitionCounter = 0;
	htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	HAL_TIM_PWM_Init(&htim3);

	HAL_TIM_PWM_ConfigChannel(&htim3, &sOC, TIM_CHANNEL_1);  /* CH1 → A6 → 电机3 */
}

void PWM_SetFreq(uint16_t FreqHz)
{
	if (FreqHz < 100)   FreqHz = 100;
	if (FreqHz > 20000) FreqHz = 20000;

	motor_arr = 1000000 / FreqHz - 1;              /* 1MHz / FreqHz */

	__HAL_TIM_SET_AUTORELOAD(&htim2, motor_arr);
	__HAL_TIM_SET_AUTORELOAD(&htim3, motor_arr);
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, motor_arr / 2);  /* 保持 50% */
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, motor_arr / 2);
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, motor_arr / 2);
}

/* 电机1: TIM2_CH2, 电机2: TIM2_CH1, 电机3: TIM3_CH1 */

void PWM_Start1(void) { HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2); }
void PWM_Start2(void) { HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1); }
void PWM_Start3(void) { HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); }
void PWM_Stop1(void)  { HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2); }
void PWM_Stop2(void)  { HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1); }
void PWM_Stop3(void)  { HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1); }
