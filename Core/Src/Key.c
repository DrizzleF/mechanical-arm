/**
 * ============================================================
 *  Key 模块 — 按键扫描
 *  STM32F411CEU6, KEY1=B12, KEY2=B13
 *  上拉输入，按下为低电平，5ms 消抖
 * ============================================================
 */

#include "Key.h"
#include "Delay.h"

void Key_Init(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();

	GPIO_InitTypeDef sGPIO = {0};
	sGPIO.Pin   = GPIO_PIN_12 | GPIO_PIN_13;
	sGPIO.Mode  = GPIO_MODE_INPUT;
	sGPIO.Pull  = GPIO_PULLUP;
	sGPIO.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &sGPIO);
}

uint8_t Key1_Pressed(void)
{
	if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET) {
		Delay_ms(5);
		return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET);
	}
	return 0;
}

uint8_t Key2_Pressed(void)
{
	if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_RESET) {
		Delay_ms(5);
		return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_RESET);
	}
	return 0;
}
