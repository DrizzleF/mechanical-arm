/**
 * ============================================================
 *  Motors 模块 — 步进电机驱动
 *  STM32F411CEU6, HAL
 *
 *  42电机: PWM(STEP) + GPIO(DIR/EN/MS)
 *  ULN2003: 4 GPIO, 8拍半步, BSRR 原子操作
 * ============================================================
 */

#include "Motors.h"
#include "pwm.h"
#include "Delay.h"

/* ====== 42电机 DIR ====== */
#define M1_DIR_PORT   GPIOA
#define M1_DIR_PIN    GPIO_PIN_5       /* A5 */
#define M2_DIR_PORT   GPIOA
#define M2_DIR_PIN    GPIO_PIN_4       /* A4 */
#define M3_DIR_PORT   GPIOA
#define M3_DIR_PIN    GPIO_PIN_7       /* A7 */

/* ====== EN 共用 ====== */
#define M_EN_PORT     GPIOB
#define M_EN_PIN      GPIO_PIN_9       /* B9, 低有效 */

/* ====== MS 微步共用 ====== */
#define MS_PORT       GPIOC
#define MS1_PIN       GPIO_PIN_13      /* C13 */
#define MS2_PIN       GPIO_PIN_14      /* C14 */
#define MS3_PIN       GPIO_PIN_15      /* C15 */
#define MS_PINS       (MS1_PIN | MS2_PIN | MS3_PIN)

/* ====== ULN2003 ====== */
#define ULN_PORT      GPIOB
#define ULN_PIN1      GPIO_PIN_0       /* B0 */
#define ULN_PIN2      GPIO_PIN_1       /* B1 */
#define ULN_PIN3      GPIO_PIN_2       /* B2 */
#define ULN_PIN4      GPIO_PIN_10      /* B10 */
#define ULN_PINS      (ULN_PIN1 | ULN_PIN2 | ULN_PIN3 | ULN_PIN4)

/* ================================================================
 *  ULN2003 8 拍半步序列
 * ================================================================ */

static const uint16_t uln_seq[8] = {
	GPIO_PIN_0,                              /* A        */
	GPIO_PIN_0 | GPIO_PIN_1,                 /* AB       */
	GPIO_PIN_1,                              /* B        */
	GPIO_PIN_1 | GPIO_PIN_2,                 /* BC       */
	GPIO_PIN_2,                              /* C        */
	GPIO_PIN_2 | GPIO_PIN_10,                /* CD       */
	GPIO_PIN_10,                             /* D        */
	GPIO_PIN_10 | GPIO_PIN_0,                /* DA       */
};

static int8_t uln_pos = 0;

/* ================================================================
 *  初始化
 * ================================================================ */

void Motor_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();

	GPIO_InitTypeDef sGPIO = {0};
	sGPIO.Mode  = GPIO_MODE_OUTPUT_PP;
	sGPIO.Pull  = GPIO_NOPULL;
	sGPIO.Speed = GPIO_SPEED_FREQ_HIGH;

	/* DIR: A4/A5/A7, 默认 CW */
	sGPIO.Pin = M1_DIR_PIN | M2_DIR_PIN | M3_DIR_PIN;
	HAL_GPIO_Init(GPIOA, &sGPIO);
	HAL_GPIO_WritePin(GPIOA, sGPIO.Pin, GPIO_PIN_RESET);

	/* EN: B9, 默认高电平 = 失能 */
	sGPIO.Pin = M_EN_PIN;
	HAL_GPIO_Init(GPIOB, &sGPIO);
	HAL_GPIO_WritePin(M_EN_PORT, M_EN_PIN, GPIO_PIN_SET);

	/* MS: C13/C14/C15, 默认全步 */
	sGPIO.Pin = MS_PINS;
	HAL_GPIO_Init(GPIOC, &sGPIO);
	HAL_GPIO_WritePin(MS_PORT, MS_PINS, GPIO_PIN_RESET);

	/* ULN2003: B0/B1/B2/B10, 默认全关 */
	sGPIO.Pin = ULN_PINS;
	HAL_GPIO_Init(GPIOB, &sGPIO);
	HAL_GPIO_WritePin(ULN_PORT, ULN_PINS, GPIO_PIN_RESET);

	/* PWM: TIM2+TIM3, 默认 1kHz */
	PWM_Init();
}

/* ================================================================
 *  42 步进电机
 *
 *  注意：三路电机共用 TIM2/TIM3 频率
 *        调用 Motor_SetSpeed() 同时改变三路电机的步进频率
 * ================================================================ */

void Motor_SetSpeed(uint16_t FreqHz)
{
	PWM_SetFreq(FreqHz);
}

void Motor_SetDir(uint8_t motor, uint8_t dir)
{
	switch (motor) {
		case MOTOR_1:
			HAL_GPIO_WritePin(M1_DIR_PORT, M1_DIR_PIN,
				dir ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
		case MOTOR_2:
			HAL_GPIO_WritePin(M2_DIR_PORT, M2_DIR_PIN,
				dir ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
		case MOTOR_3:
			HAL_GPIO_WritePin(M3_DIR_PORT, M3_DIR_PIN,
				dir ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
	}
}

void Motor_Start(uint8_t motor)
{
	HAL_GPIO_WritePin(M_EN_PORT, M_EN_PIN, GPIO_PIN_RESET);  /* EN=0 使能 */

	switch (motor) {
		case MOTOR_1: PWM_Start1(); break;
		case MOTOR_2: PWM_Start2(); break;
		case MOTOR_3: PWM_Start3(); break;
	}
}

void Motor_Stop(uint8_t motor)
{
	switch (motor) {
		case MOTOR_1: PWM_Stop1(); break;
		case MOTOR_2: PWM_Stop2(); break;
		case MOTOR_3: PWM_Stop3(); break;
	}
}

void Motor_SetMicroStep(MicroStep_Mode mode)
{
	HAL_GPIO_WritePin(MS_PORT, MS_PINS, GPIO_PIN_RESET);     /* 先清零 */
	if (mode & 0x01) HAL_GPIO_WritePin(MS_PORT, MS1_PIN, GPIO_PIN_SET);
	if (mode & 0x02) HAL_GPIO_WritePin(MS_PORT, MS2_PIN, GPIO_PIN_SET);
	if (mode & 0x04) HAL_GPIO_WritePin(MS_PORT, MS3_PIN, GPIO_PIN_SET);
}

/* ================================================================
 *  ULN2003 步进电机 (28BYJ-48)
 *
 *  使用 BSRR 寄存器原子操作设置多根引脚
 *  8 拍 = 1 个完整步距角
 *  4096 拍 = 1 圈 (64 减速比 × 64 步距角)
 * ================================================================ */

void ULN2003_StepCW(void)
{
	uln_pos = (uln_pos + 1) & 0x07;
	GPIOB->BSRR = (uint32_t)ULN_PINS << 16;     /* 清除旧相: 写 BRR */
	GPIOB->BSRR = uln_seq[uln_pos];              /* 设置新相: 写 BSRR */
}

void ULN2003_StepCCW(void)
{
	uln_pos = (uln_pos - 1) & 0x07;
	GPIOB->BSRR = (uint32_t)ULN_PINS << 16;
	GPIOB->BSRR = uln_seq[uln_pos];
}

void ULN2003_Stop(void)
{
	HAL_GPIO_WritePin(ULN_PORT, ULN_PINS, GPIO_PIN_RESET);
	uln_pos = 0;
}

void ULN2003_RunSteps(uint8_t dir, uint32_t steps, uint16_t delay_us)
{
	for (uint32_t i = 0; i < steps; i++) {
		if (dir == DIR_CW) {
			for (uint8_t j = 0; j < 8; j++) {
				GPIOB->BSRR = (uint32_t)ULN_PINS << 16;
				GPIOB->BSRR = uln_seq[j];
				Delay_us(delay_us);
			}
		} else {
			for (int8_t j = 7; j >= 0; j--) {
				GPIOB->BSRR = (uint32_t)ULN_PINS << 16;
				GPIOB->BSRR = uln_seq[j];
				Delay_us(delay_us);
			}
		}
	}
	ULN2003_Stop();
}

void ULN2003_RunAngle(uint8_t angle, uint8_t dir, uint16_t speed_us)
{
	uint32_t steps = 4096UL * angle / 360;       /* 4096拍/圈 × 角度/360 */
	ULN2003_RunSteps(dir, steps, speed_us);
}
